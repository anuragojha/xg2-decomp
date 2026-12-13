extern unsigned long long func_80061B38();
long long func_80061C70(long long a, long long b) { int neg = 0; if (a < 0) { a = -a; neg = 1; } if (b < 0) { b = -b; neg = !neg; } a = func_80061B38(a, b); if (neg) { a = -a; } return a; }
