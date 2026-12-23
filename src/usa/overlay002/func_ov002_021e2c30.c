#include "../game/ov002_duel.h"

extern void func_ov002_021c9a4c(int a, int b, int c);
extern void func_ov002_021d46ac(unsigned short a, unsigned short b, unsigned short c, unsigned short d);

void func_ov002_021e2c30(int arg0, int arg1, int arg2) {
    if (arg2 != ((data_ov002_022cf08c.players[arg0 & 1].slots[11].flags >> arg1) & 1)) {
        func_ov002_021c9a4c(arg0, arg1, arg2);
        func_ov002_021d46ac((unsigned short)((arg0 != 0 ? 0x8000 : 0) | 0x22), arg1, arg2, 0);
    }
}
