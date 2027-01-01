#pragma once

#include <stddef.h>
#include <stdint.h>

#include "fault_abi.h"

/* This thread's fault handler (fault_abi.h says what arrives): fn runs as a
 * plain function; when it returns, the thread goes on with f->regs, its SSE
 * and AVX registers as they were. stack and size: where it runs (at least
 * PEOS_FAULT_STACK_MIN bytes), or NULL and 0 for the thread's own stack.
 * fn NULL: no handler. 0, or -1 (no "jit" capability, a bad stack). */
#define PEOS_FAULT_STACK_MIN 16384u

typedef void (*peos_fault_fn)(peos_fault_t *f);
int64_t peos_fault_handler(peos_fault_fn fn, void *stack, size_t size);
