#include "../game/match_record.h"

extern void func_02049868(int x);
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
        if (func_0204987c()->state == 1) {
            if (data[0] == 1) func_0204987c()->unk204 = 0;
            index = data[1];
            func_0204987c()->unk2c8[index] = data[2];
            p = func_0204987c();
            ((struct Context *)p)->slots[index] = func_0204987c()->unk1f8;
            if (BYTE(func_0204987c(),0x15) == 0 || BYTE(func_0204987c(),0x15) == 1) {
                p = func_0204987c();
                BYTE(p,0x16) = BYTE(func_0204987c(),0xd);
            }
            BYTE(func_0204987c(),0x1a5) = 0;
            func_02049868(9);
        }
        func_0204bae8(a,3);
        break;
    case 3:
        if (func_0204987c()->state == 0x10) {
            func_0204987c()->unk1cc |= 1 << a;
            value = data[0] | (data[1] << 8);
            if (value > func_0204987c()->unk1a8) func_0204987c()->unk1a8 = value;
            mask = func_0204b05c(0);
            if (mask != func_0204987c()->unk1cc) return;
            for (i = 1; i <= BYTE(func_0204987c(),0xd); i++) {
                func_0204bae8(func_0204987c()->unk2c8[i],4);
            }
            func_02049868(0x11);
        } else {
            func_0204bae8(a,4);
        }
        break;
    case 4:
        if (func_0204987c()->state != 9) return;
        func_0204c398(4);
        break;
    }
}
