/* port/src/p32.h: P32 for the port's own code that shares game structures or reads the game's globals (the
 * game's own definition is in include/common.h): a pointer the game keeps in memory is 4 bytes, also in the
 * 64-bit build. docs/PORT_64BIT.md */
#pragma once
#ifndef P32
#if defined(_WIN64) || defined(__x86_64__)
#define P32 __ptr32 __uptr
#else
#define P32
#endif
#endif
/* PC_FN(f): call through a 4-byte function pointer (see include/common.h); C only (__typeof__) */
#ifndef PC_FN
#if (defined(_WIN64) || defined(__x86_64__)) && !defined(__cplusplus) && defined(__clang__)
#define PC_FN(f) ((__typeof_unqual__(*(f)) *)(f))
#elif (defined(_WIN64) || defined(__x86_64__)) && !defined(__cplusplus)
#define PC_FN(f) ((__typeof__(*(f)) *)(f))
#else
#define PC_FN(f) (f)
#endif
#endif
