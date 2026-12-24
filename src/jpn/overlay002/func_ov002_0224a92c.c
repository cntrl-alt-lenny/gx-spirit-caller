#include "../game/ov002_duel.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int x);
extern int Ov002_CardHasAttribute(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_0224a92c(int player, int card, int unused2) {
    int idx = 0;
    Ov002CardWord *row;
    Ov002Player *base;
    int side = player & 1;
    if (data_ov002_022cf08c.players[side].graveCount <= idx) return;
    {
        base = &data_ov002_022cf08c.players[side];
        row = data_ov002_022cf08c.players[side].grave;
        do {
            unsigned int id = row->id;
            unsigned int attr;
            if (Card_IsMonster(id) != 0) {
                attr = Card_GetAttribute(card);
                if (Ov002_CardHasAttribute(id, attr) != 0) {
                Ov002_AddToCardList(player, 14, idx);
            }
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
