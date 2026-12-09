#include "texbypass.hpp"


void cmp32() {
    asm volatile(
        ""
    );
}

void jmpcheck() {
    asm volatile(
        ""
    );
}

namespace tbypass {

    void hook() {
    // 48 8B C8 48 8B D6 E8 ?? ?? ?? ?? 48 85 C0 40 0F B6 ED
    // 89 7c 24 ?? 44 8b ef e8

    }

}