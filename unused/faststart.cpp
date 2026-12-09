// #include <mutex>
// #include <condition_variable>

// #include "mem.hpp"
// #include "faststart.hpp"
// #include "polyhook2/Detour/x64Detour.hpp"

// void* pxigncode3 = nullptr;
// std::uint64_t* xignparam1 = 0ull;
// using xigncode3 = std::uint64_t(__fastcall*)(std::uint64_t*, std::int64_t);
// auto xc3 = std::bit_cast<xigncode3>(pxigncode3);

// void* pIFn = nullptr;
// using InitFn = void(*)();
// InitFn IFn = nullptr;

// void(*lg)() = nullptr;

// bool islogin = false;
// std::uint64_t logincallback = 0ull;
// std::unique_ptr<PLH::x64Detour> login_ptr;

// std::mutex mx;
// std::condition_variable cv;

// void loginfn() {
//     islogin = true;
//     cv.notify_one();
//     PLH::FnCast(logincallback, lg)();
// }

// void FastFn() {
//     if (!CheckCurrentExecutableSignature()) { return; }

//     void* plogin = nullptr;
//     void* pstutter1 = nullptr;
//     void* pxignparam = nullptr;

//     const char* loginbyte = "c6 83 ?? ?? ?? ?? ?? c6 05"
//     const char* stutter1byte = "ff 50 ?? 85 c0 0f 88 ?? ?? ?? ?? 4c 8d 05"
//     const char* xignparambyte = "48 8b 0d ?? ?? ?? ?? 48 8b 01 48 8b 5c 24 ?? 48 83 c4"
//     const char* xignbyte = "48 8b c4 55 41 54 41 55 41 56 41 57 48 8d 68 ?? 48 81 ec ?? ?? ?? ?? 48 c7 45 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 45 ?? 48 8b f9 48 89 4d"
//     const char* initfuncbyte = "48 8b c4 55 41 54 41 55 41 56 41 57 48 8d a8 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 48 c7 44 24 ?? ?? ?? ?? ?? 48 89 58 ?? 48 89 70 ?? 48 89 78 ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 85 ?? ?? ?? ?? 45 33 ed"

//     mem::PatternScan(loginbyte, plogin);
//     mem::PatternScan(initfuncbyte, pIFn);
//     mem::PatternScan(xignbyte, pxigncode3);
//     mem::PatternScan(stutter1byte, pstutter1);
//     mem::PatternScan(xignparambyte, pxignparam);

//     if (pstutter1 != nullptr) { mem::Patch(std::bit_cast<void*>(pstutter1), mem::nop_11, sizeof(mem::nop_11)); }

//     // login_ptr = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(plogin), std::bit_cast<uint64_t>(&loginfn), &logincallback);
//     // login_ptr->hook();

//     // xc3 = std::bit_cast<xigncode3>(pxigncode3);
//     // xignparam1 = std::bit_cast<uint64_t*>(mem::moduleBase + mem::FindRVA(mem::moduleBase, pxignparam, 3, 7));
//     // if (xc3 != nullptr && xignparam1 != 0ull) { xc3(xignparam1, 0); }

//     // std::unique_lock lk(mx);
//     // cv.wait(lk, []{ return islogin; });

//     // IFn = std::bit_cast<InitFn>(pIFn);
//     // if (IFn != nullptr) { IFn(); }

//     // lk.unlock();
// }
