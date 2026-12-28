#include "../game/ov002_effect_steps.h"

/* Ov002_QueueDrawCards records this event with these details for each card, but not at all if the
 * deck is too small for the whole draw. */
#define EVENT_CARD_DRAWN 25
typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 hasReason : 1;              /* 0 when Ov002_QueueDrawCards was given reason 0 */
    u32 pad11 : 21;
} DrawDetails;

/* In the opponent's turn, after a draw that was queued without a reason. */
int Ov002_CanActivateDropOff(Ov002Effect *effect) {
    int player = effect->player;

    if (TURN.turnPlayer != 1 - player) {
        return 0;
    }
    if (effect->event == EVENT_CARD_DRAWN) {
        return ((DrawDetails *)&effect->value)->hasReason == 0;
    }
    return 0;
}
