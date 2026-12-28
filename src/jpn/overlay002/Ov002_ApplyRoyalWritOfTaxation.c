#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Card_HasSameName(int first, int second);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int effectId, int value);

void Ov002_ApplyRoyalWritOfTaxation(int cardId) {
    int pass, side;
    unsigned int index;
    Ov002Node *entry;

    for (pass = 0; pass < 2; pass++) {
        side = DUEL.turnPlayer ^ pass;
        index = SLOT(side, PLAYER_EFFECTS).chain;
        while (index != 0) {
            entry = &DUEL.nodes[index];
            index = entry->next;
            if (entry->kind == 1 && entry->effectId == ROYAL_WRIT_OF_TAXATION &&
                    Card_HasSameName(entry->value, cardId) != 0) {
                Ov002_QueueShowCardEffect(side, ROYAL_WRIT_OF_TAXATION);
                Ov002_QueueLoseLifePointsByEffect(side, 1000, 0, ROYAL_WRIT_OF_TAXATION);
                Ov002_QueueUpdateEffectNodeToClear(
                        side, PLAYER_EFFECTS, ROYAL_WRIT_OF_TAXATION, entry->value);
            }
        }
    }
}
