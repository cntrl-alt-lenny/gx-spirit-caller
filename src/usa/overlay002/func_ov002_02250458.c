#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int func_0202eee4(int card);
extern unsigned int Card_GetLevel(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void func_ov002_02250458(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && func_0202eee4(id) != 0 && (int)Card_GetLevel(id) <= 4) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
