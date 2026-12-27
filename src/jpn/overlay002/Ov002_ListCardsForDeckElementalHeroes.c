#include "../game/ov002_effect_steps.h"

extern int Card_IsElementalHero(int id);

void Ov002_ListCardsForDeckElementalHeroes(int targetPlayer, int unusedEffectId, int unusedFilter) {
    int player = targetPlayer & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;

    if (i < DUEL.players[player].deckCount) {
        base = &DUEL.players[(u32)player];
        p = base->deck;
        do {
            if (Card_IsElementalHero(p->id) != 0) {
                Ov002_AddToCardList(targetPlayer, DECK, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
