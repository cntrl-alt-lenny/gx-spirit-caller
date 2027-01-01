#include "game/ov002_player_fields.h"
#include "game/ov002_chain.h"
#include "game/ov002_turn.h"
#include "game/ov002_activation.h"
#include "game/ov002_events.h"
#include "game/ov002_list_actions.h"
#include "game/ov002_slot_stats.h"

/* Whether the player can reply to the event with a card on the field, in the hand or in the
 * Graveyard. With applyFilter, cards on the field and in the hand must also pass
 * Ov002_MatchesEventReplyFilter. */
int Ov002_HasEventReply(int player, int applyFilter) {
    int side, slot, id;
    Ov002CardWord *card;
    Ov002Player *row;
    unsigned handIndex;

    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            id = Ov002_GetSlotCardId(side, slot);
            if (id && Ov002_CanActivateSlotAgainstEffect(player, side, slot, 0)) {
                if (!applyFilter || Ov002_MatchesEventReplyFilter(player, id)) {
                    return 1;
                }
            }
        }
    }
    handIndex = 0;
    /* handCount, spelled out to keep the original's addressing. */
    if (handIndex < *(unsigned *)((char *)gOv002_HandCounts + (player & 1) * sizeof(Ov002Player))) {
        row = &DUEL.players[player & 1];
        card = row->hand;
        do {
            id = card->id;
            if (Ov002_CanActivateHandAgainstEffect(player, handIndex, 0)) {
                if (!applyFilter || Ov002_MatchesEventReplyFilter(player, id)) {
                    return 1;
                }
            }
            handIndex++;
            card++;
        } while (handIndex < row->handCount);
    }
    return Ov002_CountListableCards(player, 0xfffe, GRAVE) != 0;
}
