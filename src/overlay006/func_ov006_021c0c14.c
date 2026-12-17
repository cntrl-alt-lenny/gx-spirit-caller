extern void *func_0208dd9c(void);
extern void func_02094504(int value, void *dst, int size);
extern void Fill32(int value, void *dst, int size);
extern int func_ov006_021cb0d8(int *dst, int *src, int v);
extern int func_ov006_021cb158(int *dst, int kind, int digit, int x, int y);
/* Signed division returns the quotient in r0 and the remainder in r1. */
extern long long func_020b3870(int numerator, int denominator);
extern int data_ov006_0225e138[];
typedef struct { short x, y; } Position;
extern Position data_ov006_021cc118[];
extern short data_ov006_021cc20c[][9];
extern struct Values { char pad[0x817e]; unsigned short values[5][9]; } data_ov006_0224f448;
typedef struct { char pad[4]; int data[15]; int flag; char pad3[12]; int mode; } Work;

int func_ov006_021c0c14(Work *w) {
    int *ctx = data_ov006_0225e138;
    char *vram = func_0208dd9c();
    int divisor;
    int y;
    int j;
    int value;
    Position *pos;
    int x;
    int i;

    func_02094504(0, vram + 0x1040, 0x400);
    for (x = 0; x < 32; x++) Fill32(0, vram + 0x1440 + x * 32, 4);
    if (w->mode == 4) return 1;
    func_ov006_021cb0d8(ctx, w->data, (int)(vram + 0x40));

    for (i = 0; i < 9; i++) {
        int baseX;
        pos = &data_ov006_021cc118[i];
        baseX = pos->x;
        y = pos->y + 3;

        if (data_ov006_021cc20c[w->mode][i] == 0 || w->flag == 5) {
            divisor = 1000;
            value = data_ov006_0224f448.values[w->mode][(unsigned)i];
            x = baseX + (value < 1000 ? 0 : -1);

            for (j = 0; j < 4; j++) {
                if (value >= divisor || (value == 0 && divisor == 1)) {
                    func_ov006_021cb158(ctx, 2, (int)func_020b3870((int)(func_020b3870(value, divisor * 10) >> 32), divisor), x, y);
                    x += 4;
                }
                divisor /= 10;
            }
        } else {
            func_ov006_021cb158(ctx, 2, 15, baseX, y);
        }
    }
    return 1;
}
