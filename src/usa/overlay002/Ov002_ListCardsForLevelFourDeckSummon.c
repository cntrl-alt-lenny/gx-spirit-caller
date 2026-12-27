#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForLevelFourDeckSummon(int player, int unused1, int unused2) {
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf08c.players[player & 1].deckCount;
    if (i < count) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_GetLevel(id) == 4) {
                    if (func_ov002_021ca360(player, id) != 0) {
                        Ov002_AddToCardList(player, DECK, i);
                    }
                }
            }
            i++;
            row++;
        } while (i < base->deckCount);
    }
}
