#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseGraverobber(int turnPlayer) {
    int i, j, side;
    for (i = 0; i < 2; i++) {
        side = turnPlayer ^ i;
        if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, GRAVEROBBER)) {
            for (j = DUEL.players[side & 1].handCount - 1; j >= 0; j--) {
                Ov002CardWord *card = &DUEL.players[side & 1].hand[j];
                if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, GRAVEROBBER, COPY_AT(card))) {
                    Ov002_QueueShowCardEffect(side, GRAVEROBBER);
                    Ov002_DiscardHandCard(side, j, 0);
                }
            }
            {
                for (j = FIRST_BACK_ROW; j <= FIELD_SLOT; j++) {

                    if (SLOT(side, j).card.id && SLOT(side, j).faceUp == 0) {
                        if (Ov002_SlotHasEffectValue(
                                    side, PLAYER_EFFECTS, GRAVEROBBER, COPY(SLOT(side, j).card))) {
                            Ov002_QueueShowCardEffect(side, GRAVEROBBER);
                            Ov002_SendSlotToGraveBySourceCardId(side, j, 0, GRAVEROBBER);
                        }
                    }
                }
            }
            Ov002_QueueRemoveSlotEffect(side, PLAYER_EFFECTS, GRAVEROBBER, 1);
            return 0;
        }
    }
    return 1;
}
