#include "../game/ov004_core.h"

extern unsigned char data_02104acc[];
extern unsigned int func_02006178(void);
extern unsigned int func_02006160(void);
extern void func_02006110(int *out_a, int *out_b);
extern void func_020060f4(int *out_a, int *out_b);
extern void func_ov004_021cc13c(void);
extern void func_ov004_021cc1c4(void);
void func_ov004_021cc3bc(void) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    int z, y, x;
    s->action = 0;
    if (s->selection < 0) s->selection = 0;
    if (func_02006178() != 0 || func_02006160() != 0) {
        func_02006110(&z, &x);
        func_020060f4(&z, &y);
        if (x < 32) return;
        y += s->scroll;
        if (y < 99 || y >= 123) return;
        if (z >= 9 && z < 112) {
            s->action = 1;
            s->selection = 0;
            if (func_02006160() != 0) func_ov004_021cc13c();
        }
        if (z >= 117 && z < 220) {
            s->action = 2;
            s->selection = 1;
            if (func_02006160() != 0) func_ov004_021cc1c4();
        }
    } else {
        if (s->selection == 0 && (*(unsigned short *)(data_02104acc + 0x54) & 1)) {
            s->action = 1;
            func_ov004_021cc13c();
        } else if ((*(unsigned short *)(data_02104acc + 0x54) & 2) ||
                   (s->selection == 1 && (*(unsigned short *)(data_02104acc + 0x54) & 1))) {
            s->action = 2;
            s->selection = 1;
            func_ov004_021cc1c4();
        } else if (*(unsigned short *)(data_02104acc + 0x54) & 0x20) {
            s->selection = 0;
        } else if (*(unsigned short *)(data_02104acc + 0x54) & 0x10) {
            s->selection = 1;
        }
    }
}
