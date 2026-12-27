#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForBabycerasaurus(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf08c.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[side].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[side];
        do {
            int id = row->id;
            if (Card_GetType(id) == 9) {
                if ((int)Card_GetLevel(id) <= 4) {
                    if (func_ov002_021ca360(player, id) != 0) {
                        Ov002_AddToCardList(player, DECK, idx);
                    }
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
