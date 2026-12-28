#include "../game/ov002_field.h"
#include "game/card_ids.h"

extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flags);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);

/* Check the copy removed from the hand for the life point penalty. */
void Ov002_QueueRemoveHandCardAndCheckPenalty(int player, int handIndex) {
    if (handIndex < 0) {
        return;
    }

    Ov002CardWord *card = Ov002_GetCardWord(player, HAND, handIndex);
    Ov002_QueueRemoveFromPlayByHandCopy(player, card, 0);

    int copy = COPY_AT(card);

    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, GRAVEROBBER, copy) == 0) {
        return;
    }

    Ov002_QueueShowCardEffect(player, GRAVEROBBER);
    Ov002_QueueLoseLifePointsByEffect(player, 2000, 0, GRAVEROBBER);
}
