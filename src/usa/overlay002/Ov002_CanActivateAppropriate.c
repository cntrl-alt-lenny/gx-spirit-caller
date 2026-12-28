#include "../game/ov002_effect_steps.h"

/* Recorded by Ov002_QueueDrawCards for each card; bit 9 of the details is the drawing player. */
#define EVENT_CARD_DRAWN 25
typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 reason : 1;                 /* the draw had a reason other than 0 */
    u32 pad11 : 21;
} DrawDetails;

/* For a card the opponent draws outside the Draw Phase. */
int Ov002_CanActivateAppropriate(Ov002Effect *effect) {
    if (effect->event == EVENT_CARD_DRAWN) {
        if (((DrawDetails *)&effect->value)->player == effect->player) {
            return 0;
        }
        return DUEL.phase != DRAW_PHASE;
    }
    return 0;
}
