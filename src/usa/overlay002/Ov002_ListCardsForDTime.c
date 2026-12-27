#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsDestinyHero(int id);
extern unsigned int Card_GetLevel(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForDTime(int a, int unused, int limitArg) {
    u32 limit = limitArg;
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            u32 id = p->id;
            if (Card_IsDestinyHero(id) != 0 && Card_GetLevel(id) <= limit)
                Ov002_AddToCardList(a, DECK, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
