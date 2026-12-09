#ifndef INLASM_HPP
#define INLASM_HPP

namespace inlasm {

// fastest way to force close application
__attribute__((naked))
inline void fast_exit() {
    asm(
        "mov $-1, %rcx     \n\t"
        "xor %edx, %edx    \n\t"
        "mov %rcx, %r10    \n\t"
        "mov $0x2c, %eax   \n\t"
        "syscall           \n\t"
        "ud2               \n\t"
    );
}

}

#endif
