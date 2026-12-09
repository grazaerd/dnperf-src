#include <cstring>
typedef unsigned int* (__fastcall *ReallocFunc)(void*, unsigned int*, unsigned int, int, int, int);

extern void* qword_1412526A0;
extern int dword_140E7AA80[];

inline __int64 __fastcall sub_140CF3130(unsigned __int8* a1, int a2, unsigned __int16 a3, const void* a4, int Src)
{
    __int64 v6 = a2;
    unsigned __int8 v7 = a1[480];
    __int64 v10 = *(__int64*)a1;
    __int64 v11 = *(__int64*)(v10 + 26235808);
    unsigned int* v12 = *(unsigned int**)(v11 + 8 * v7);
    unsigned int** v13 = (unsigned int**)(v11 + 8 * v7);

    if ((unsigned int)(v12[0] - v12[1]) <= 0x10000)
    {
        unsigned int v14 = (v12[0] + 1048591) & 0xFFFFFFF0;
        ReallocFunc reallocFn = (ReallocFunc)(*(void***)qword_1412526A0)[1];

        unsigned int* v15 = reallocFn(qword_1412526A0, v12, v14 + 8, 0, 0, 0);
        v15[0] = v14;
        *v13 = v15;

        v7 = a1[480];
        v10 = *(__int64*)a1;
    }

    int v16 = (unsigned __int16)Src;
    unsigned int* v17 = *(unsigned int**)(*(__int64*)(v10 + 26235808) + 8LL * v7);
    unsigned int v18 = v17[0];

    Src = (2 * ((unsigned __int16)Src | ((a3 | (v6 << 16)) << 10))) | 1;
    unsigned int v19 = v17[1];

    if (v19 + 4 < v18)
    {
        memmove((char*)v17 + v19 + 8, &Src, 4);
        v17[1] += 4;
        v19 = v17[1];
        v18 = v17[0];
    }

    unsigned int v20 = v16 * dword_140E7AA80[v6];
    __int64 result = v19 + v20;

    if ((unsigned int)result < v18)
    {
        result = (__int64)memmove((char*)v17 + v19 + 8, a4, v20);
        v17[1] += v20;
    }

    return result;
}
