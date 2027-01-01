#pragma once

#include <stdint.h>

#include "proc_abi.h"

/* Faults handed to the program (docs/java-port-plan.md, phase 1). A thread
 * that touches a page it may not, divides by zero or runs an instruction
 * that is not one ends its program, unless that thread asked to know: then
 * its own handler runs, in the same thread, with the address and all the
 * registers; it may change them, and the thread goes on from there. What a
 * JVM and an emulator do on purpose.
 *
 * Not a signal: only this thread's own faults, at the moment they happen.
 * Nothing arrives from outside, there are no masks and nobody sends one.
 *
 * SYS_FAULT_HANDLER(entry, user, stack, size): this thread's handler
 * (capability "jit"; entry 0: none, as every thread starts). On a fault the
 * kernel writes a peos_fault_t below the thread's stack pointer (128 bytes
 * below: the red zone stays), or at the top of stack when one was given and
 * the thread is not on it already (for a fault that says the stack is
 * over), and goes to entry with its address in rdi and rsp on it.
 * SYS_FAULT_RETURN(peos_fault_t *): the registers in it become the thread's.
 * It comes back (-1) only when they cannot be.
 *
 * A handler may fault too, and is called again; PEOS_FAULT_DEPTH of them
 * one inside the other end the program, as a fault with no room for the
 * peos_fault_t does. Use libpeos's peos_fault_handler (peos/fault.h). */

#define PEOS_FAULT_DEPTH 4u

/* peos_fault_t.kind */
#define PEOS_FAULT_MEMORY      1u   /* addr: a page that is not there or not allowed */
#define PEOS_FAULT_GENERAL     2u   /* an address no page can have, or a privileged instruction; addr 0 */
#define PEOS_FAULT_DIVIDE      3u   /* an integer division by zero, or too big */
#define PEOS_FAULT_FLOAT       4u   /* a floating point exception the program unmasked */
#define PEOS_FAULT_INSTRUCTION 5u   /* not an instruction */
#define PEOS_FAULT_ALIGN       6u   /* the alignment check the program turned on */

/* peos_fault_t.access, for PEOS_FAULT_MEMORY */
#define PEOS_FAULT_WRITE 0x1u       /* a write (else a read) */
#define PEOS_FAULT_EXEC  0x2u       /* an instruction there */
#define PEOS_FAULT_ZONE  0x4u       /* inside the program's mmap memory: not allowed, rather than nothing there */

typedef struct {
    uint32_t kind;
    uint32_t access;
    uint64_t addr;
    uint64_t user;                  /* as given to SYS_FAULT_HANDLER */
    uint64_t fpu;                   /* libpeos: the XSAVE area the handler's end restores (its first 512 bytes as FXSAVE) */
    uint32_t vector;                /* the CPU's own number and code, for who wants them */
    uint32_t error;
    peos_thread_regs_t regs;        /* the handler may change them */
} peos_fault_t;
