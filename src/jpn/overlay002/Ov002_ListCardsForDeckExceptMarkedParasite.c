#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

void Ov002_ListCardsForDeckExceptMarkedParasite(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *p;

    if (i < DUEL.players[player & 1].deckCount) {
        p = DUEL.players[player & 1].deck;
        do {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE, p->index * 2 +
                    p->player) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            p++;
        } while (i < DUEL.players[player & 1].deckCount);
    }
}
