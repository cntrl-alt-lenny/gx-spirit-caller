#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_02252b20(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[b0].graveCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            int id = row->id;
            if (Card_GetType(id) == 1 && (int)Card_GetLevel(id) <= 3) {
                Ov002_AddToCardList(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
