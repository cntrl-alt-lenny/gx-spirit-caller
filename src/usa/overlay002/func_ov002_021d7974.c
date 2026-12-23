#include "../game/ov002_duel.h"

extern void func_ov002_02254944(int a);
extern int func_ov002_021baf88(int id);
extern int func_0202e274(int unused0);
extern unsigned int func_0202b824(int id);
extern void func_ov002_021d721c(int player, Ov002CardWord *card, int flags, int kind, int active, int mode);
extern void func_ov002_021e267c(int player, int a, int b, int c);
void func_ov002_021d7974(int player, int index, int flag) {
    int kind = 14;
    Ov002CardWord *cards;
    func_ov002_02254944(player);
    if (flag != 0 && func_ov002_021baf88(0x19da) != 0) {
        if (func_0202e274(data_ov002_022cf08c.players[player & 1].hand[index].id) != 0)
            kind = 12;
        else
            kind = 13;
    }
    cards = data_ov002_022cf08c.players[player & 1].hand;
    func_ov002_021d721c(player, &cards[index], 0x1000, kind, 0, 0);
    if (func_0202b824(cards[index].id) == 1)
        func_ov002_021e267c(player, 0x14e2, 2, 0);
}
