#include "../game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_02248fa8(int player, int arg1, int unused2) {
    unsigned i;
    int target;
    Ov002CardWord *p;
    switch (arg1) {
    case 0x1232: target = 0x1117; break;
    case 0x12de: target = 0xfc9; break;
    }
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    p = data_ov002_022cf08c.players[player & 1].deck;
    do {
        int id = p->id;
        if (Card_HasSameName(id, target) != 0 && func_ov002_021ca310(player, id) != 0)
            Ov002_AddToCardList(player, 13, i);
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
