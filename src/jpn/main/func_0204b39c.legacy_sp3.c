#include "../game/match_record.h"

extern int func_0204b7dc(int a0, int a1);
extern int func_0204bbd8(int mask);
extern void func_0204bed0(int mode);
extern long long OS_GetTick(void);
extern unsigned long long _ll_udiv(unsigned long long, unsigned long long);
#define FIELD(type, off) (*(type *)((char *)DwcMatch_GetWork() + off))
int func_0204b39c(void) {
    unsigned long long elapsed;
    if (FIELD(int, 0x198) == 8 || FIELD(int, 0x198) == 14 || FIELD(int, 0x198) == 15) {
        unsigned long long now = OS_GetTick();
        elapsed = _ll_udiv((now - FIELD(unsigned long long, 0x1e0)) << 6, 0x82ea);
    } else {
        return 1;
    }
    switch (FIELD(int, 0x198)) {
    case 8:
        if (elapsed > 6000) {
            if (func_0204b7dc(FIELD(int, 0xf4), 14) == 0) return 0;
        }
        break;
    case 14:
        if (elapsed > 6000) {
            FIELD(unsigned char, 0x1a4)++;
            if (FIELD(unsigned char, 0x1a4) > 5) {
                if (func_0204bbd8(FIELD(int, 0x1d0)) == 0) return 0;
                if (FIELD(unsigned char, 0xd) != 0) {
                    FIELD(unsigned char, 0x1a4) = 0;
                    {
                        MatchRecord *h = DwcMatch_GetWork();
                        long long now = OS_GetTick();
                        h->unk1e0 = (int)now;
                        h->unk1e4 = (int)(now >> 32);
                    }
                } else {
                    func_0204bed0(2);
                }
            } else {
                int i;
                for (i = 1; i <= FIELD(unsigned char, 0xd); i++) {
                    if (!(FIELD(int, 0x1d0) & (1 << *(unsigned char *)((char *)DwcMatch_GetWork() + i + 0x2c8)))) {
                        if (func_0204b7dc(DwcMatch_GetWork()->unkf4[i], 13) == 0) return 0;
                    }
                }
            }
        }
        break;
    case 15:
        if (elapsed > FIELD(unsigned short, 0x1aa)) func_0204bed0(2);
        break;
    }
    return 1;
}
