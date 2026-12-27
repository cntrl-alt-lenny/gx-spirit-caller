#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern int func_0204b850(int a0, int a1);
extern int func_0204bc4c(int mask);
extern void func_0204bf44(int action);
extern unsigned long long _ll_udiv(unsigned long long, unsigned long long);
struct Slots { char pad[0xf4]; int slots[1]; };
#define FIELD(type, off) (*(type *)((char *)DwcMatch_GetWork() + off))
int func_0204b410(void) {
    unsigned long long elapsed;
    if (FIELD(int, 0x1a0) == 8 || FIELD(int, 0x1a0) == 14 || FIELD(int, 0x1a0) == 15) {
        unsigned long long now = OS_GetTick();
        elapsed = _ll_udiv((now - FIELD(unsigned long long, 0x1e8)) << 6, 0x82ea);
    } else {
        return 1;
    }
    switch (FIELD(int, 0x1a0)) {
    case 8:
        if (elapsed > 6000) {
            if (func_0204b850(FIELD(int, 0xf4), 14) == 0) return 0;
        }
        break;
    case 14:
        if (elapsed > 6000) {
            FIELD(unsigned char, 0x1ac)++;
            if (FIELD(unsigned char, 0x1ac) > 5) {
                if (func_0204bc4c(FIELD(int, 0x1d8)) == 0) return 0;
                if (FIELD(unsigned char, 0xd) != 0) {
                    FIELD(unsigned char, 0x1ac) = 0;
                    {
                        char *h = (char *)DwcMatch_GetWork();
                        long long now = OS_GetTick();
                        *(int *)(h + 0x1e8) = (int)now;
                        *(int *)(h + 0x1ec) = (int)(now >> 32);
                    }
                } else {
                    func_0204bf44(2);
                }
            } else {
                int i;
                for (i = 1; i <= FIELD(unsigned char, 0xd); i++) {
                    if (!(FIELD(int, 0x1d8) & (1 << *(unsigned char *)((char *)DwcMatch_GetWork() + i + 0x2d0)))) {
                        if (func_0204b850(((struct Slots *)DwcMatch_GetWork())->slots[i], 13) == 0) return 0;
                    }
                }
            }
        }
        break;
    case 15:
        if (elapsed > FIELD(unsigned short, 0x1b2)) func_0204bf44(2);
        break;
    }
    return 1;
}
