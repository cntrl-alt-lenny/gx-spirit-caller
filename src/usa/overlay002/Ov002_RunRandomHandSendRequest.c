#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"

/* Takes up to `count` random cards from the hand, one a call, until the hand is empty. replyValues[1]
 * counts the ones still to go, replyValues[0] keeps the last copy. Returns 1 when done. */
int Ov002_RunRandomHandSendRequest(int side, int opposingEffect, int count, int discard) {
    int index;
    Ov002CardWord *card;
    switch (DUEL.requestState) {
    case 0:
        DUEL.replyValues[1] = count;
        if (count == 0 || DUEL.players[side & 1].handCount == 0) {
            return 1;
        }
        Ov002_BeginEventGroup();
        DUEL.requestState++;
        return 0;
    case 1:
        if (DUEL.replyValues[1] && DUEL.players[side & 1].handCount) {
            index = Ov002_Random(DUEL.players[side & 1].handCount);
            Ov002_QueueCommand(
                    (side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CYCLE_HAND_HIGHLIGHT, 0, 0, 0);
            card = &DUEL.players[side & 1].hand[index];
            Ov002_QueueShowTargetCopy(side, HAND, COPY_AT(card));
            if (discard) {
                Ov002_DiscardHandCard(side, index, opposingEffect);
            } else {
                Ov002_SendHandCardToGrave(side, card, opposingEffect != 0);
            }
            DUEL.replyValues[0] = COPY_AT(card);
            DUEL.replyValues[1]--;
            return 0;
        }
        DUEL.requestState++;
        return 0;
    case 2:
        Ov002_EndEventGroup();
        return 1;
    }
    return 1;
}
