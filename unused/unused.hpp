//todo: current hotspot is memset

// bool __fastcall sub_140CBA110(void **a1, signed int a2)
// {
//   void *v2; // rcx

//   v2 = *a1;
// //   if ( a2 < 0 )
// //     a2 = -1;
//     // asm volatile("pause")
//     // if (a2 == 0xFFFFFFFF) {
//       // return WaitForSingleObject(v2, 2000) == 0;

//     // }
//       return WaitForSingleObject(v2, 1500) == 0;
// }

// void* sknaddress = nullptr;
// using PFN_SknShadow = void(*)();
// PFN_SknShadow PFN_SS = (PFN_SknShadow)sknaddress;
//     const char* var = "\\resource\\stateeffect\\freezing.skn";
//     static const size_t len1 = strlen(var);
//     std::uint64_t SknNames = 0ULL;
//     void* JmpBack = nullptr;
// // __attribute__((noinline))
// int nomemcmp_16(const char* a, const char* b) {
//     const __m128i* ptr_a = reinterpret_cast<const __m128i*>(a);
//     const __m128i* ptr_b = reinterpret_cast<const __m128i*>(b);

//     const __m128i vec_a1 = _mm_load_si128(ptr_a + 1);
//     const __m128i vec_b1 = _mm_load_si128(ptr_b + 1);

//     const __m128i cmp1 = _mm_cmpeq_epi8(vec_a1, vec_b1);
//     if (_mm_movemask_epi8(cmp1) != 0xFFFF) {
//         return -1;
//     }

//     return 0;
// }
// void SknShadow() {
//     // asm volatile (
//     // "push %rax\n\t"
//     // "push %rbx\n\t"
//     // "push %rcx\n\t"
//     // "push %rdx\n\t"
//     // "push %rsi\n\t"
//     // "push %rdi\n\t"
//     // "push %r8\n\t"
//     // "push %r9\n\t"
//     // "push %r10\n\t"
//     // "push %r11\n\t"
//     // "push %r12\n\t"
//     // "push %r13\n\t"
//     // "push %r14\n\t"
//     // "push %r15\n\t"
//     // );

//     // 96 or 0x60
//     asm
//     (
//         "lea -96(%%rbx), %%rbx\n\t"
//         "mov %%rbx, %[SknNamesAsm]\n\t"
//         ::
//         [SknNamesAsm] "m" (SknNames)
//     );

//     // To get the file directory of skn
//     // Maybe a TODO: check if valid memory?
//     if (nomemcmp_16(var, (const char*)SknNames) == 0) {
//         // asm volatile (
//         // "pop %r15\n\t"
//         // "pop %r14\n\t"
//         // "pop %r13\n\t"
//         // "pop %r12\n\t"
//         // "pop %r11\n\t"
//         // "pop %r10\n\t"
//         // "pop %r9\n\t"
//         // "pop %r8\n\t"
//         // "pop %rdi\n\t"
//         // "pop %rsi\n\t"
//         // "pop %rdx\n\t"
//         // "pop %rcx\n\t"
//         // "pop %rbx\n\t"
//         // "pop %rax\n\t"
//         // );
//         // asm  (
//         // "add $40, %rsp \n\t"
//         // );
//         asm  (
//         "jmp *%[JmpBackAsm] \n\t"
//         :: [JmpBackAsm] "m" (JmpBack)
//         );
//     }

//     // asm volatile (
//     // "pop %r15\n\t"
//     // "pop %r14\n\t"
//     // "pop %r13\n\t"
//     // "pop %r12\n\t"
//     // "pop %r11\n\t"
//     // "pop %r10\n\t"
//     // "pop %r9\n\t"
//     // "pop %r8\n\t"
//     // "pop %rdi\n\t"
//     // "pop %rsi\n\t"
//     // "pop %rdx\n\t"
//     // "pop %rcx\n\t"
//     // "pop %rbx\n\t"
//     // "pop %rax\n\t"
//     // );
//     return PLH::FnCast(g_TestCallBack5, PFN_SS)();
// }
// typedef unsigned char uchar;
// typedef unsigned long ulong;
// typedef unsigned int uint;

// __attribute__((optimize("-funroll-all-loops,-fno-tree-loop-distribute-patterns")))
// void newmemcpy(void *__restrict__ dstp,
//                void *__restrict__ srcp,
//                uint len) {
//     uchar *dst = static_cast<uchar *>(dstp);
//     uchar *src = static_cast<uchar *>(srcp);
//     uint i = 0;
//     // for (uint32_t prefetch_offset = 0; prefetch_offset < 128 && prefetch_offset < len; prefetch_offset += 64) {
//     //     _mm_prefetch(reinterpret_cast<const char *>(src + prefetch_offset), _MM_HINT_NTA);
//     // }
//     for (; i + 32 <= len; i += 32) {
//         __m256i data = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(src + i));
//         _mm256_storeu_si256(reinterpret_cast<__m256i *>(dst + i), data);
//     }

//     for (; i < len; i++) {
//         dst[i] = src[i];
//     }
// }

// __attribute__((optimize("-fno-tree-loop-distribute-patterns")))
// void memset_sse2(void* dest, int value, size_t size) {
//     unsigned char* ptr = static_cast<unsigned char*>(dest);
//     size_t remaining = size;

//     __m256i fill = _mm256_set1_epi8(static_cast<char>(value));

//     while (remaining >= 32) {
//         _mm256_storeu_si256(reinterpret_cast<__m256i*>(ptr), fill);
//         ptr += 32;
//         remaining -= 32;
//     }

//     while (remaining > 0) {
//         *ptr++ = static_cast<unsigned char>(value);
//         remaining--;
//     }
// }

// typedef void (__fastcall *task_callback_fn)(__int64 obj, __int64 arg);
// task_callback_fn fnc = nullptr;
// typedef void (__fastcall *task_update_fn)(__int64 obj, __int64 time);
// task_update_fn fnu = nullptr;
// typedef __int64 (__fastcall *task_virtual32_fn)(__int64 obj);
// task_virtual32_fn fnm = nullptr;
// #define LODWORD(x) (*((DWORD*)&(x)))
// bool __fastcall sub_140AFC450(__int64 a1)
// {
//   DWORD Time;
//   __int64 v3;
//   __int64 v4;
//   __int64 v5;
//   __int64 v6;
//   __int64 v7;
//   DWORD v8;
//   float v9;
//   __int64 v10;
//   __int64 v11;
//   task_update_fn* v12;
//   __int64 v13;

//   Time = timeGetTime();
//   v3 = 0x0;//qword_141367798;
//   v4 = 0;           //qword_141367798
//   *(std::uint64_t *)(0 + 280) = Time;
//   *(float *)(v3 + 288) = (float)(int)(Time - *(std::uint32_t *)(a1 + 40)) * 0.001;
//   v5 = *(std::uint64_t *)(a1 + 8);

//   if ( (*(std::uint64_t *)(a1 + 16) - v5) >> 3 )
//   {
//     while (1)
//     {
//       v6 = *(std::uint64_t *)(v5 + 8 * v4);

//       if (*(std::uint8_t *)(v6 + 12))
//         break;

//       if (!*(std::uint8_t *)(v6 + 28))
//         goto LABEL_14;

//       if (!(unsigned __int8)fnm(*(std::uint64_t *)(v6 + 88)))
//         goto LABEL_10;

//       v7 = *(std::uint64_t *)(v6 + 88);
//       v8 = timeGetTime();
//       v9 = *(float *)(v7 + 56);
//       v10 = v8 - *(std::uint32_t *)(v7 + 84);

//       if (v9 != 1.0)
//         v10 = *(std::uint64_t *)(v7 + 64) + (unsigned int)(int)(float)((float)(v10 - *(std::uint32_t *)(v7 + 64)) * v9);

//       v11 = v10 + *(std::uint64_t *)(v7 + 72);
//       *(std::uint64_t *)(v6 + 64) = v11;

//       v12 = *(task_update_fn**)v6;

//       *(float *)(v6 + 80) = (float)(v11 - *(std::uint32_t *)(v6 + 72)) / 1000.0;

//       v12[1](v6, v11);

//       if (!*(std::uint8_t *)(v6 + 86))
//       {
//         *(std::uint64_t *)(v6 + 72) = v11;

// LABEL_10:
//         v13 = 0;
//         if (*(std::uint8_t *)(a1 + 32) == 1)
//           v13 = 60;

//         fnu(*(std::uint64_t *)(v6 + 88), v13);

// LABEL_14:
//         if (*(std::uint8_t *)(v6 + 84) == 1)
//         {
//           fnc(a1, *(unsigned int *)(v6 + 8));
//           LODWORD(v4) = v4 - 1;

//           if (*(std::uint8_t *)(v6 + 85))
//           {
//             task_callback_fn fn = (*(task_callback_fn**)v6)[0];
//             fn(v6, 1);
//           }
//         }

//         goto LABEL_17;
//       }

//       *(std::uint8_t *)(v6 + 86) = 0;

// LABEL_17:
//       v5 = *(std::uint64_t *)(a1 + 8);
//       v4 = (unsigned int)(v4 + 1);

//       if ((unsigned int)v4 >= (unsigned __int64)((*(std::uint64_t *)(a1 + 16) - v5) >> 3))
//         return *(std::uint64_t *)(a1 + 8) != *(std::uint64_t *)(a1 + 16);
//     }

//     task_virtual32_fn fn = *(task_virtual32_fn*)(*(std::uint64_t*)v6 + 32);
//     fn(*(std::uint64_t *)(v5 + 8 * v4));

//     goto LABEL_14;
//   }

//   return *(std::uint64_t *)(a1 + 8) != *(std::uint64_t *)(a1 + 16);
// }

// // ---- tunables ----
// static constexpr double    kHz          = 25.0;
// static constexpr uintptr_t RVA_UIUpdate = 0xC2F560; // sub_140C2F560, sig: 48 83 EC 38 0F 29 74 24 ? 48 8D 0D
//                                                     // IDB RVA only — must match your live exe version
// static constexpr float     kMaxDt       = 0.100f;   // clamp accumulated dt (100 ms)

// using UpdateFn = int64_t (__fastcall*)(float dt);

// static UpdateFn g_orig          = nullptr;
// static int64_t  g_intervalTicks = 1;   // one throttle interval, in QPC ticks
// static int64_t  g_nextRunTick   = 0;   // QPC deadline for next fire
// static int64_t  g_lastRet       = 0;   // return value of last g_orig() call
// static float    g_accumDt       = 0.0f;

// static inline int64_t Now()
// {
//     LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart;
// }

// std::unique_ptr<PLH::x64Detour> bone_ptr2;

// static int64_t __fastcall Hook_UIUpdate(float dt)
// {
//     const int64_t now = Now();

//     if (now < g_nextRunTick) {
//         g_accumDt += dt;               // keep logical time, skip the call
//         return g_lastRet;
//     }

//     // Advance deadline by whole intervals so we don't drift if we're late.
//     // The do/while drops missed slots rather than bursting them.
//     do { g_nextRunTick += g_intervalTicks; }
//     while (g_nextRunTick <= now);

//     g_accumDt = std::min(g_accumDt + dt, kMaxDt);
//     const float d = g_accumDt;
//     g_accumDt = 0.0f;
//     return g_lastRet = g_orig(d);
// }

// void Install()
// {
//     LARGE_INTEGER f; QueryPerformanceFrequency(&f);

//     g_intervalTicks = static_cast<int64_t>(static_cast<double>(f.QuadPart) / kHz);
//     if (g_intervalTicks <= 0) g_intervalTicks = 1;

//     g_nextRunTick = Now();
//     g_accumDt     = 0.0f;
//     g_lastRet     = 0;

//     void* target = reinterpret_cast<void*>(
//         reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)) + RVA_UIUpdate);
//     if (!target) return;

//     bone_ptr2 = std::make_unique<PLH::x64Detour>(
//         std::bit_cast<uint64_t>(target),
//         std::bit_cast<uint64_t>(&Hook_UIUpdate),
//         reinterpret_cast<uint64_t*>(&g_orig));
//     bone_ptr2->hook();
// }