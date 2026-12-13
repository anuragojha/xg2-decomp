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
#define va_arg(ap, T) (*(T *)((ap += sizeof(T)) - sizeof(T)))
#define va_ptr va_arg
#define va_last(ap) (((s32 *)(ap))[-1])
#define va_skip(ap) (ap += 4)
#endif
extern u16 D_80182E68;
extern s16 D_80182E74, D_80182E76, D_80182E90, D_80182E92, D_80182E94, D_80182E96;
extern u8 D_80182E9C;
extern s32 D_80182E7C, D_80182EA4, D_80182E6C, D_80182E84;
extern u16 D_80182468[];
void func_80065BDC(s32, u16 *, s32);
void func_8006541C(s32);
void func_80063E2C(PC_DECL_AS(u8, s32));
void func_80063E4C(u8);
void func_80063ED0(PC_DECL_AS(s8, s32));
void func_80063EE4(PC_DECL_AS(u8, s32));
void func_80063EF4(s32);
void func_80066400(s32, u16 *, u16 *);
void func_80065694(u16 *, s32);
void func_80065764(u16 *, s32);
void func_800657A8(u16 *, s32);
void func_80065838(u16 *, f64);

s32 func_80066574(s32 arg0, u8 *fmt, ...) {
    u16 buf[128];
    s32 start;
    va_list ap;
    s32 v;
    s32 n;
    u8 *s;

    D_80182E68 = 0;
    va_start(ap, fmt);
    start = D_80182E74;
    while (*fmt != 0) {
        switch (*fmt) {
        case 'r':
            func_80065BDC(arg0, D_80182468, 0);
            D_80182E94 = D_80182E74 = va_arg(ap, s32);
            D_80182E96 = D_80182E76 = va_arg(ap, s32);
            D_80182E92 = va_arg(ap, s32);
            D_80182E90 = va_arg(ap, s32);
            break;
        case 'x':
            func_80065BDC(arg0, D_80182468, 0);
            D_80182E74 = va_arg(ap, s32);
            break;
        case 'y':
            func_80065BDC(arg0, D_80182468, 0);
            D_80182E76 = va_arg(ap, s32);
            break;
        case 'm':
            func_80065BDC(arg0, D_80182468, 0);
            D_80182E9C = va_arg(ap, s32);
            break;
        case 't':
            func_80063E2C(PC_NUM_AS(u8, va_arg(ap, s32)));
            break;
        case 'z':
            v = va_arg(ap, s32);
            if (D_80182E7C != 0 && v != D_80182EA4) {
                func_80065BDC(arg0, D_80182468, 0);
                func_8006541C(arg0);
            }
            func_80063E4C(v);
            break;
        case 'p':
            func_80063ED0(PC_NUM_AS(s8, va_arg(ap, s32)));
            break;
        case 'h':
            func_80063EE4(PC_NUM_AS(u8, va_arg(ap, s32)));
            break;
        case 'c':
            if (D_80182E6C != 0xFF00FF) {
                func_80065BDC(arg0, D_80182468, 0);
                func_8006541C(arg0);
            }
            func_80063EF4(va_arg(ap, s32));
            break;
        case 'C':
            v = va_arg(ap, s32);
            D_80182E84 = (D_80182E84 & 0xFF000000) | (v & 0xFFFFFF);
            break;
        case 'g':
            func_80065BDC(arg0, D_80182468, 0);
            func_8006541C(arg0);
            D_80182E6C = va_arg(ap, s32);
            break;
        case 'l':
            va_skip(ap);
            D_80182E84 = (D_80182E84 & 0xFFFFFF) | (va_last(ap) << 24);
            break;
        case '\\':
            D_80182E7C = 0;
            break;
        case '/':
            D_80182E7C = 1;
            break;
        case 's':
            func_80066400(arg0, D_80182468, va_ptr(ap, u16 *));
            break;
        case 'a':
            s = va_ptr(ap, u8 *);
            v = 0;
            while (*s != 0) {
                buf[v++] = *s++;
            }
            buf[v] = 0;
            func_80066400(arg0, D_80182468, buf);
            break;
        case 'b':
            buf[0] = va_arg(ap, s32);
            buf[1] = 0;
            func_80066400(arg0, D_80182468, buf);
            break;
        case 'd':
            func_80065694(buf, va_arg(ap, s32));
            func_80066400(arg0, D_80182468, buf);
            break;
        case 'i':
            func_80065764(buf, va_arg(ap, s32));
            func_80066400(arg0, D_80182468, buf);
            break;
        case '#':
        case '$':
            func_800657A8(buf, va_arg(ap, s32));
            func_80066400(arg0, D_80182468, buf);
            break;
        case 'f':
            func_80065838(buf, va_arg(ap, f64));
            func_80066400(arg0, D_80182468, buf);
            break;
        case '\n':
            buf[0] = '\n';
            buf[1] = 0;
            func_80066400(arg0, D_80182468, buf);
            break;
        }
        fmt++;
        if (D_80182E68 >= 121) {
            func_80065BDC(arg0, D_80182468, 0);
        }
    }
    func_80065BDC(arg0, D_80182468, 0);
    return D_80182E74 - start;
}
