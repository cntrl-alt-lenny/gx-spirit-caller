#include "../game/ov002_event_detail.h"
#include "../game/ov002_turn.h"

int Ov002_CanActivateDropOff(Ov002Effect *effect) {
    int player = effect->player;

    if (TURN.turnPlayer != 1 - player) {
        return 0;
    }
    if (effect->event == EVENT_CARD_DRAWN) {
        return effect->detail.draw.hasReason == 0;
    }
    return 0;
}
