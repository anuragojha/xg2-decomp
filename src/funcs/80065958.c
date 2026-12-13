#ifdef PC_STDARG
#include <stdarg.h>
#define va_ptr PC_VA_PTR
#define va_skip(ap) ((void)0)
#define va_last(ap) va_arg(ap, s32)
#else
#ifdef TARGET_PC
#define va_list n64_va_list  /* (the C runtime declares its own va_list) */
#endif
typedef u8 *P32 va_list;
#define va_start(ap, last) (ap = (u8 *)&(last) + 4)
#define va_arg(ap, T) (((T *)(ap += sizeof(T)))[-1])
#define va_ptr va_arg
#define va_last(ap) (((s32 *)(ap))[-1])
#define va_skip(ap) (ap += 4)
#endif
void func_80065618(); void func_80065694(); void func_80065764(); void func_80065838(u16 *, f64); void func_80065958(u16 *dst, u8 *fmt, ...) { va_list ap; va_start(ap, fmt); for (; *fmt != 0; fmt++) { if (*fmt == 37) { fmt++; switch (*fmt) { case 115: func_80065618(dst, va_ptr(ap, u16 *)); while (*dst != 0) { dst++; } break; case 97: { u8 *s = va_ptr(ap, u8 *); while (*s != 0) { *dst++ = *s++; } } break; case 100: func_80065694(dst, va_arg(ap, s32)); while (*dst != 0) { dst++; } break; case 105: func_80065764(dst, va_arg(ap, s32)); while (*dst != 0) { dst++; } break; case 102: func_80065838(dst, va_arg(ap, f64)); while (*dst != 0) { dst++; } break; case 0: fmt--; break; case 37: *dst++ = 37; break; } } else { *dst++ = *fmt; } } *dst = 0; }


