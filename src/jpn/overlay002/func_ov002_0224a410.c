#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_0224a410(int player, int unused1, int unused2) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (Card_IsMonster(row->id)) Ov002_AddToCardList(player, 14, idx);
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
