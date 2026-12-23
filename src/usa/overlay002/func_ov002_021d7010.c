#include "../game/ov002_duel.h"

extern void func_ov002_021d6ccc(int arg0, int arg1);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021d6d80(int arg0, int arg1);
void func_ov002_021d7010(int flag, unsigned short arg1, unsigned short arg2) {
    unsigned char a = arg1;
    int b = (arg1 >> 8) & 0xff;
    unsigned char c = arg2;
    int d = (arg2 >> 8) & 0xff;
    unsigned short id2 = data_ov002_022cf08c.players[c & 1].slots[d].card.id;
    unsigned short id1 = data_ov002_022cf08c.players[a & 1].slots[b].card.id;
    if (id1 == 0 || id2 == 0) return;
    func_ov002_021d6ccc(arg1, arg2);
    func_ov002_021d6ccc(arg2, arg1);
    func_ov002_021d46ac((unsigned short)((flag ? 0x8000 : 0) | 0x3e), arg1, arg2, 0);
    func_ov002_021d6d80(arg1, arg2);
    func_ov002_021d6d80(arg2, arg1);
}
