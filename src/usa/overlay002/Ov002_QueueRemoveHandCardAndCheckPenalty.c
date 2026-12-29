#include "../game/ov002_field.h"
#include "game/card_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"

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
