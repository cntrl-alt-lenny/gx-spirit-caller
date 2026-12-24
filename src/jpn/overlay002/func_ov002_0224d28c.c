#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Ov002_CardHasAttribute(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_0224d28c(int player, int unused, int mode) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf08c.players[side].graveCount;
    if (count > idx) {
        int id;
        Ov002CardWord *row = data_ov002_022cf08c.players[side].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[side];
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Ov002_CardHasAttribute(id, mode ? 2 : 1) != 0) {
                    Ov002_AddToCardList(player, 14, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
