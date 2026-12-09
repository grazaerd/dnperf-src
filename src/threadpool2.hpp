// WinThreadPool.h
//
// Minimal, fast, efficient wrapper around the native Windows OS thread pool
// (Vista+ Thread Pool API). Targets Windows 10 22H2 -> Windows 11 (latest).
//
// Why this instead of a std::thread + mutex + condition_variable pool:
//   - Uses the same worker pool the OS/CLR/COM use internally (ntdll/kernelbase).
//   - Threads are created/destroyed by the OS on demand (dynamic injection,
//     starvation detection) instead of a fixed set you manage yourself.
//   - No hand-rolled task queue, no mutex around a std::queue, no busy work
//     on the hot submit path.
//   - Blocking wait uses WaitOnAddress/WakeByAddressAll (Win8+): a futex-like
//     primitive, no kernel event/CS object needed for the common case.
//
// Requires: Windows 8+ (WaitOnAddress). Fine for the Win10 22H2 / Win11 target.
// Link: Kernel32.lib (default). No extra libs needed with the Win10/11 SDK.
//
// C++17.

#pragma once

#if !defined(_WIN32)
#  error "WinThreadPool.h is Windows-only"
#endif

#ifndef WIN32_LEAN_AND_MEAN
#  define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#  define NOMINMAX
#endif
#include <windows.h>

#include <atomic>
#include <future>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>

class WinThreadPool {
public:
    explicit WinThreadPool(DWORD minThreads = 0,
                           DWORD maxThreads = 0,
                           bool  longRunning = false)
    {
        pool_ = CreateThreadpool(nullptr);

        SYSTEM_INFO si;
        GetSystemInfo(&si);
        const DWORD hwThreads = si.dwNumberOfProcessors ? si.dwNumberOfProcessors : 1;

        if (minThreads == 0) minThreads = 1;
        if (maxThreads == 0) maxThreads = hwThreads * (longRunning ? 4u : 2u);
        if (maxThreads < minThreads) maxThreads = minThreads;

        SetThreadpoolThreadMinimum(pool_, minThreads);
        SetThreadpoolThreadMaximum(pool_, maxThreads);

        cleanup_ = CreateThreadpoolCleanupGroup();
        if (!cleanup_) {
            DWORD err = GetLastError();
            CloseThreadpool(pool_);
        }

        InitializeThreadpoolEnvironment(&env_);
        SetThreadpoolCallbackPool(&env_, pool_);
        SetThreadpoolCallbackCleanupGroup(&env_, cleanup_, nullptr);
        if (longRunning)
            SetThreadpoolCallbackRunsLong(&env_);
    }

    ~WinThreadPool()
    {
        CloseThreadpoolCleanupGroupMembers(cleanup_, /*fCancelPendingCallbacks=*/FALSE, nullptr);
        CloseThreadpoolCleanupGroup(cleanup_);
        DestroyThreadpoolEnvironment(&env_);
        CloseThreadpool(pool_);
    }

    WinThreadPool(const WinThreadPool&)            = delete;
    WinThreadPool& operator=(const WinThreadPool&) = delete;

    template <typename F, typename... Args>
    void submit_detached(F&& f, Args&&... args)
    {
        auto bound = [fn = std::forward<F>(f),
                      args_tuple = std::make_tuple(std::forward<Args>(args)...)]() mutable {
            std::apply(std::move(fn), std::move(args_tuple));
        };
        using Fn = decltype(bound);
        auto* ctx = new Ctx<Fn>{this, std::move(bound)};
        pending_.fetch_add(1, std::memory_order_relaxed);

        BOOL ok = TrySubmitThreadpoolCallback(&WinThreadPool::TrampolineDetached<Fn>, ctx, &env_);
        if (!ok) {
            DWORD err = GetLastError();
            on_task_done();
            delete ctx;
        }
    }

    template <typename F, typename... Args>
    auto submit(F&& f, Args&&... args)
        -> std::future<std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>>
    {
        using R = std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>;

        auto task = std::make_shared<std::packaged_task<R()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...));
        std::future<R> fut = task->get_future();

        auto* ctx = new TaskCtx<R>{this, std::move(task)};
        pending_.fetch_add(1, std::memory_order_relaxed);

        BOOL ok = TrySubmitThreadpoolCallback(&WinThreadPool::TrampolineTask<R>, ctx, &env_);
        if (!ok) {
            DWORD err = GetLastError();
            on_task_done();
            delete ctx;
        }
        return fut;
    }

    void wait_idle() noexcept
    {
        for (;;) {
            long cur = pending_.load(std::memory_order_acquire);
            if (cur == 0)
                return;
            WaitOnAddress(&pending_, &cur, sizeof(cur), INFINITE);
        }
    }

    size_t pending() const noexcept { return static_cast<size_t>(pending_.load(std::memory_order_acquire)); }

    void set_thread_limits(DWORD minThreads, DWORD maxThreads) noexcept
    {
        SetThreadpoolThreadMinimum(pool_, minThreads);
        SetThreadpoolThreadMaximum(pool_, maxThreads);
    }

private:
    template <typename Fn>
    struct Ctx {
        WinThreadPool* pool;
        Fn fn;
    };
    template <typename R>
    struct TaskCtx {
        WinThreadPool* pool;
        std::shared_ptr<std::packaged_task<R()>> task;
    };

    void on_task_done() noexcept
    {
        if (pending_.fetch_sub(1, std::memory_order_acq_rel) == 1)
            WakeByAddressAll(&pending_);
    }

    template <typename Fn>
    static void CALLBACK TrampolineDetached(PTP_CALLBACK_INSTANCE, PVOID rawCtx)
    {
        std::unique_ptr<Ctx<Fn>> ctx(static_cast<Ctx<Fn>*>(rawCtx));
        WinThreadPool* pool = ctx->pool;
        try { ctx->fn(); } catch (...) { }
        pool->on_task_done();
    }

    template <typename R>
    static void CALLBACK TrampolineTask(PTP_CALLBACK_INSTANCE, PVOID rawCtx)
    {
        std::unique_ptr<TaskCtx<R>> ctx(static_cast<TaskCtx<R>*>(rawCtx));
        WinThreadPool* pool = ctx->pool;
        (*ctx->task)();
        pool->on_task_done();
    }

    PTP_POOL           pool_    = nullptr;
    PTP_CLEANUP_GROUP  cleanup_ = nullptr;
    TP_CALLBACK_ENVIRON env_{};
    std::atomic<long>  pending_{0};
};

inline WinThreadPool tpool2(1,1,true);
