#include "game/ov002_duel.h"

extern void func_ov002_02254a2c(int a);
extern int func_ov002_021bb068(int id);
extern int func_0202e2c8(int unused0);
extern unsigned int func_0202b878(int id);
extern void func_ov002_021d730c(int player, Ov002CardWord *card, int flags, int kind, int active, int mode);
extern void func_ov002_021e276c(int player, int a, int b, int c);
void func_ov002_021d7a64(int player, int index, int flag) {
    int kind = 14;
    Ov002CardWord *cards;
    func_ov002_02254a2c(player);
    if (flag != 0 && func_ov002_021bb068(0x19da) != 0) {
        if (func_0202e2c8(data_ov002_022cf16c.players[player & 1].hand[index].id) != 0)
            kind = 12;
        else
            kind = 13;
    }
    cards = data_ov002_022cf16c.players[player & 1].hand;
    func_ov002_021d730c(player, &cards[index], 0x1000, kind, 0, 0);
    if (func_0202b878(cards[index].id) == 1)
        func_ov002_021e276c(player, 0x14e2, 2, 0);
}
