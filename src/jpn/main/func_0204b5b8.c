#include "../game/match_record.h"

extern int func_02046948(void);
extern void DwcMatch_SetState(int);
extern int func_0204b05c(int);
extern int func_0204b0c0(int, int);
extern int func_0204b7dc(int, int);
extern int func_0204bd50(int);
extern void func_0204bed0(int);
extern long long OS_GetTick(void);
extern unsigned long long _ll_udiv(unsigned long long, unsigned long long);
#define FIELD(type, off) (*(type *)((char *)DwcMatch_GetWork() + off))
int func_0204b5b8(int a0, int a1, int a2) {
    if (func_02046948() != 6) return 1;
    switch (a1) {
    case 13:
        if (FIELD(int, 0x198) != 8) {
            DwcMatch_SetState(8);
            func_0204bd50(a2);
        }
        if (func_0204b7dc(a0, 14) == 0) return 0;
        break;
    case 14:
        if (FIELD(int, 0x198) == 14) {
            unsigned long long now = OS_GetTick();
            if ((_ll_udiv((now - FIELD(unsigned long long, 0x1e0)) << 6, 0x82ea) >> 1) > 300) {
                unsigned long long elapsed = (_ll_udiv((now - FIELD(unsigned long long, 0x1e0)) << 6, 0x82ea) >> 1) - 300;
                if (elapsed > FIELD(unsigned short, 0x1aa)) FIELD(unsigned short, 0x1aa) = elapsed;
            }
            {
                int bit = func_0204b0c0(a0, 0);
                if (bit != 255) FIELD(int, 0x1d0) |= 1 << bit;
            }
            {
                int mask = func_0204b05c(1);
                if (mask == FIELD(int, 0x1d0)) {
                    int i;
                    for (i = 1; i <= FIELD(unsigned char, 0xd); i++) {
                        if (func_0204b7dc(DwcMatch_GetWork()->unkf4[i], 15) == 0) return 0;
                    }
                    DwcMatch_SetState(15);
                }
            }
        } else {
            if (func_0204b7dc(a0, 15) == 0) return 0;
        }
        break;
    case 15:
        if (FIELD(int, 0x198) == 8) func_0204bed0(2);
        break;
    }
    return 1;
}
