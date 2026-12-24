#include "../game/match_record.h"

extern int func_02046948(void);
extern void func_0204bae8(int, int);
extern int func_0204bbd8(int mask);
extern void func_0204bd18(void);
extern void func_0204bed0(int);
extern void func_0204c398(int);
/* This caller passes the entry in r0 although the existing C callee ignores it. */
extern int func_0204cae0(int entry);
extern int func_0204cbac(int a0);
extern long long OS_GetTick(void);
extern unsigned long long _ll_udiv(unsigned long long, unsigned long long);
#define F(t,o) (*(t *)((char *)DwcMatch_GetWork() + (o)))
int func_0204b85c(void) {
    unsigned long long elapsed;
    int i;
    if (F(int,0x198) == 9 || F(int,0x198) == 16 || F(int,0x198) == 17) {
        unsigned long long now = OS_GetTick();
        elapsed = _ll_udiv((now - F(unsigned long long,0x1d8)) << 6, 0x82ea);
    } else return 1;
    switch (F(int,0x198)) {
    case 9:
        if (elapsed > 6000) {
            if (func_02046948() == 5 && F(unsigned char,0x1a5) >= 5) {
                if (func_0204cae0(F(int,0xf4)) == 0) return 0;
            } else {
                F(unsigned char,0x1a5)++;
                func_0204bae8(F(unsigned char,0x2c8),3);
            }
        }
        break;
    case 16:
        if (elapsed > 6000) {
            F(unsigned char,0x1a3)++;
            if (F(unsigned char,0x1a3) > 5) {
                if (F(unsigned char,0x15) == 0 || F(unsigned char,0x15) == 1) {
                    func_0204bd18();
                    func_0204bed0(1);
                } else {
                    if (func_0204bbd8(F(int,0x1cc)) == 0) return 0;
                    if (F(unsigned char,0xd) != 0) {
                        MatchRecord *p;
                        long long now;
                        F(unsigned char,0x1a3) = 0;
                        p = DwcMatch_GetWork();
                        now = OS_GetTick();
                        p->unk1d8 = (int)now;
                        p->unk1dc = (int)(now >> 32);
                    } else {
                        if (func_0204cbac(F(int,0x204)) == 0) return 0;
                    }
                }
            } else {
                for (i=1; i<=F(unsigned char,0xd); i++) {
                    if (!(F(int,0x1cc) & (1 << DwcMatch_GetWork()->unk2c8[i]))) {
                        func_0204bae8(DwcMatch_GetWork()->unk2c8[i],2);
                    }
                }
            }
        }
        break;
    case 17:
        if (elapsed > F(unsigned short,0x1a8)) func_0204c398(4);
        break;
    }
    return 1;
}
