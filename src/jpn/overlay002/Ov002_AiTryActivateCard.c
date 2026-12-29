#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsUsableByEitherPlayer(int x);

/* Try the card of the rule on the own field, then on the other field, then in the hand.
 * Returns 1 after recording the first use that is legal and passes the rule's test. */
int Ov002_AiTryActivateCard(int player, const Ov002AiRule *rule) {
    int id = rule->cardId;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        int slot = 0;
        int side = player ^ pass;
        char *cursor = ROW_BYTES(side);
        Ov002Slot *entry = &CURSOR_SLOT(cursor);

        for (; slot <= FIELD_SLOT; cursor += sizeof(Ov002Slot), entry++, slot++) {
            if (id != Ov002_GetSlotCardId(side, slot)) {
                continue;
            }
            if ((CURSOR_SLOT(cursor).flags >> 6) & 1) {
                continue;
            }
            if (((CURSOR_SLOT(cursor).flags >> 1) | (CURSOR_SLOT(cursor).flags >> 2)) & 1) {
                continue;
            }
            if (side != player) {
                if (!Card_IsUsableByEitherPlayer(id) || !CURSOR_SLOT(cursor).faceUp) {
                    continue;
                }
            }
            {
                Ov002Effect effect = { 0 };
                int canUse;

                effect.id = (u16)id;
                effect.player = (u16)side;
                effect.slot = (u16)slot;
                effect.copy = (u16)COPY(entry->card);
                effect.swapPlayer = (u16)(side != player);
                if (CURSOR_SLOT(cursor).faceUp != 0) {
                    canUse = Ov002_CanUseFaceUpEffect(&effect, 0);
                } else {
                    canUse = Ov002_CanPlayHandOrSetCard(&effect, 0);
                }
                if (!canUse) {
                    continue;
                }
                if (Ov002_AiShouldSkipActivation(&effect)) {
                    continue;
                }
                if (!rule->test(&effect, 0)) {
                    continue;
                }
                TURN.selectionPlayer = player;
                Ov002_RecordSelectedAction(side, slot, 0, ACTION_ACTIVATE);
                TURN.actionRunning = 1;
                return 1;
            }
        }
    }
    {
        int handIndex = Ov002_FindInHandById(player, rule->cardId);

        if (handIndex >= 0 && Ov002_AiShouldUseHandCard(player)) {
            Ov002Effect effect = { 0 };
            {
                Ov002CardWord *hand = DUEL.players[player & 1].hand;

                effect.id = hand[handIndex].id;
                effect.player = (u16)player;
                effect.slot = HAND;
                effect.swapPlayer = 0;
                effect.copy = (u16)COPY(hand[handIndex]);
            }
            if (Ov002_CanPlayHandOrSetCard(&effect, 0) && !Ov002_AiShouldSkipActivation(&effect) &&
                    rule->test(&effect, 0)) {
                TURN.selectionPlayer = player;
                Ov002_RecordSelectedAction(player, HAND, handIndex, ACTION_ACTIVATE);
                TURN.actionRunning = 1;
                return 1;
            }
        }
    }
    return 0;
}
