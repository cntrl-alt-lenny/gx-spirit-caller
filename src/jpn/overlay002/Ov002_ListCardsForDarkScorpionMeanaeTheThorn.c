#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsDarkScorpion(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForDarkScorpionMeanaeTheThorn(int player, int arg1, int mode) {
    if (mode == 1) {
        unsigned int idx = 0;
        if (data_ov002_022cf08c.players[player & 1].deckCount > idx) {
            Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
            Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
            do {
                if (Card_IsDarkScorpion(row->id))
                    Ov002_AddToCardList(player, DECK, idx);
                idx++;
                row++;
            } while (idx < base->deckCount);
        }
    } else {
        Ov002CardWord *row;
        char *base;
        unsigned int idx = 0;
        if (data_ov002_022cf08c.players[player & 1].graveCount > idx) {
            row = data_ov002_022cf08c.players[player & 1].grave;
            base = (char *)&data_ov002_022cf08c.players[player & 1];
            do {
                if (Card_IsDarkScorpion(row->id))
                    Ov002_AddToCardList(player, GRAVE, idx);
                idx++;
                row++;
            } while (idx < *(unsigned int *)(base + 0x14));
        }
    }
}
