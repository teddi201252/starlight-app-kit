.intel_syntax noprefix
.section .text
.global _start

// Minimal C runtime entry:
// - assumes the kernel already set up a valid user stack
// - keeps the environment the parent gave (__peos_envp, for getenv)
// - calls main()
// - exits via int 0x80
.extern main

_start:
    // argc at [rsp], argv at [rsp+8], NULL, then the environment, NULL
    // (kernel/arch/x86_64/user_mode.c, build_user_stack).
    mov rdi, [rsp]        // argc
    lea rsi, [rsp+8]      // argv
    lea rdx, [rsi + rdi*8 + 8]
    mov [rip + __peos_envp], rdx

    // SysV ABI: before a call, RSP must be 16-byte aligned.
    // call then pushes return address, so main() sees RSP%16==8.
    and rsp, -16

    call main

    // rax = return code from main
    mov rdi, rax
    mov rax, 3          // PEOS_SYS_exit
    int 0x80

    hlt
    jmp .

.section .bss
.balign 8
.global __peos_envp
__peos_envp:
    .quad 0

.section .note.GNU-stack,"",@progbits
