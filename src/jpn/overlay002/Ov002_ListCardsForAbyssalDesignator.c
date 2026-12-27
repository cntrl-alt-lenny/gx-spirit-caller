#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForAbyssalDesignator(int player, int unused, int key) {
    unsigned int i = 0;
    u8 hi, lo;
    int kind;
    if (i < data_ov002_022cf08c.players[player & 1].handCount) {
        hi = (u16)key >> 8;
        lo = key;
        do {
            int id = data_ov002_022cf08c.players[player & 1].hand[i].id;
            if (hi == Card_GetType(id) && lo == Card_GetAttribute(id)) {
                Ov002_AddToCardList(player, HAND, i);
            }
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].handCount);
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].deckCount) {
        hi = (u16)key >> 8;
        lo = key;
        kind = 13;
        do {
            int id = data_ov002_022cf08c.players[player & 1].deck[i].id;
            if (hi == Card_GetType(id) && lo == Card_GetAttribute(id)) {
                Ov002_AddToCardList(player, kind, i);
            }
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
