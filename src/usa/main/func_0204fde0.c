#include "../game/match_record.h"

extern void DwcMatch_SetState(int x);
extern int func_0204b05c(int a0);
extern void func_0204bae8(int, int);
extern void func_0204c398(int);
#define BYTE(p,o) (((unsigned char *)(p))[o])
struct Context { unsigned char pad[0xf4]; int slots[32]; unsigned char pad174[0x154]; unsigned char ids[32]; };
void func_0204fde0(int a, int mode, unsigned char *data) {
    int index;
    int value;
    int mask;
    int i;
    void *p;
    switch (mode) {
    case 2:
        if (DwcMatch_GetWork()->state == 1) {
            if (data[0] == 1) DwcMatch_GetWork()->unk204 = 0;
            index = data[1];
            DwcMatch_GetWork()->unk2c8[index] = data[2];
            p = DwcMatch_GetWork();
            ((struct Context *)p)->slots[index] = DwcMatch_GetWork()->unk1f8;
            if (BYTE(DwcMatch_GetWork(),0x15) == 0 || BYTE(DwcMatch_GetWork(),0x15) == 1) {
                p = DwcMatch_GetWork();
                BYTE(p,0x16) = BYTE(DwcMatch_GetWork(),0xd);
            }
            BYTE(DwcMatch_GetWork(),0x1a5) = 0;
            DwcMatch_SetState(9);
        }
        func_0204bae8(a,3);
        break;
    case 3:
        if (DwcMatch_GetWork()->state == 0x10) {
            DwcMatch_GetWork()->unk1cc |= 1 << a;
            value = data[0] | (data[1] << 8);
            if (value > DwcMatch_GetWork()->unk1a8) DwcMatch_GetWork()->unk1a8 = value;
            mask = func_0204b05c(0);
            if (mask != DwcMatch_GetWork()->unk1cc) return;
            for (i = 1; i <= BYTE(DwcMatch_GetWork(),0xd); i++) {
                func_0204bae8(DwcMatch_GetWork()->unk2c8[i],4);
            }
            DwcMatch_SetState(0x11);
        } else {
            func_0204bae8(a,4);
        }
        break;
    case 4:
        if (DwcMatch_GetWork()->state != 9) return;
        func_0204c398(4);
        break;
    }
}
