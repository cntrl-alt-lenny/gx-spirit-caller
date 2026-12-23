#include "game/ov002_duel.h"

extern void func_ov002_021d6dbc(int arg0, int arg1);
extern void func_ov002_021d479c(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021d6e70(int arg0, int arg1);
void func_ov002_021d7054(unsigned short arg0, unsigned short arg1) {
    int a = arg0 & 0xff;
    int b = (arg0 >> 8) & 0xff;
    int c = arg1 & 0xff;
    int d = (arg1 >> 8) & 0xff;
    if (data_ov002_022cf16c.players[a & 1].slots[b].card.id == 0) return;
    if (data_ov002_022cf16c.players[c & 1].slots[d].card.id != 0) return;
    func_ov002_021d6dbc(arg0, arg1);
    func_ov002_021d479c((unsigned short)((a ? 0x8000 : 0) | 0x3d), arg0, arg1, 0);
    func_ov002_021d6e70(arg0, arg1);
}
