extern void *func_0208dd9c(void);
extern void func_02094504(int value, void *dst, int size);
extern unsigned short func_ov006_021b6d00(char *base, int idx, int flag);
extern int func_ov006_021cb0d8(int *dst, int *src, int v);
extern int func_ov006_021cb158(int *dst, int kind, int digit, int x, int y);
/* Signed division returns the quotient in r0 and the remainder in r1. */
extern long long func_020b3870(int numerator, int denominator);
extern int data_ov006_0225e138[];
extern char data_ov006_0224f448[];
typedef struct { short x, y; } Position;
extern Position data_ov006_021cc08c[];
extern Position data_ov006_021cc0a0[];
extern Position data_ov006_021cc0b4[];
extern Position data_ov006_021cc0c8[];
int func_ov006_021c0dc8(int *arg) {
    int *dst = data_ov006_0225e138;
    char *screen = (char *)func_0208dd9c() + 0x40;
    int x, last, i;
    Position *p;
    int div, y, n, value, special, xsmall, xlarge;
    int oldValue;
    if (arg[16] == 6) return 1;
    func_02094504(0, screen + 0x5c00, 0x800);
    func_ov006_021cb0d8(dst, arg + 1, (int)screen);
    switch (arg[16]) {
    case 0: case 3: case 5: i = 0; last = 3; break;
    case 1: i = 1; last = 2; break;
    case 2: i = 0; last = 1; break;
    case 6: i = 0; last = 0; break;
    default: i = 1; last = 3; break;
    }
    for (; i <= last; i++) {
        switch (arg[16]) {
        case 0: case 3: case 5: p = &data_ov006_021cc08c[i]; break;
        case 1: p = &data_ov006_021cc0a0[i]; break;
        case 2: p = &data_ov006_021cc0b4[i]; break;
        case 6: default: p = &data_ov006_021cc0c8[i]; break;
        }
        x = p->x;
        y = p->y + 3;
        oldValue = *(unsigned short *)((unsigned long)data_ov006_0224f448 + (unsigned)i * 2 + 0x816a);
        special = func_ov006_021b6d00(data_ov006_0224f448, i, 1) < oldValue;
        value = *(unsigned short *)((unsigned long)data_ov006_0224f448 + (unsigned)i * 2 + 0x816a);
        xsmall = x + 15;
        xlarge = x;
        for (div = 10000, n = 0; n < 5; div /= 10, xsmall += 4, xlarge += 7, n++) {
            if (value >= div || (value == 0 && div == 1)) {
                if (special && value >= 100)
                    func_ov006_021cb158(dst, 2, (int)func_020b3870((int)(func_020b3870(value, div * 10) >> 32), div), xsmall, y + 1);
                else
                    func_ov006_021cb158(dst, 0, (int)func_020b3870((int)(func_020b3870(value, div * 10) >> 32), div), xlarge, y);
            }
        }
        if (special) {
            int offset, actual;
            if (i == 0) {
                if (value >= 10000) offset = -11;
                else if (value >= 1000) offset = -8;
                else offset = -6;
            } else offset = -6;
            actual = func_ov006_021b6d00(data_ov006_0224f448, i, 1);
            for (div = 10000, n = 0; n < 5; div /= 10, n++) {
                if (actual >= div || (actual == 0 && div == 1))
                    func_ov006_021cb158(dst, 2, (int)func_020b3870((int)(func_020b3870(actual, div * 10) >> 32), div), x + offset + n * 4, y);
            }
            func_ov006_021cb158(dst, 2, 14, x + offset + 21, y);
        }
    }
    return 1;
}
