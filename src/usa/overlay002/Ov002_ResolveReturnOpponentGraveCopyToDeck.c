#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"

int Ov002_ResolveReturnOpponentGraveCopyToDeck(Ov002Effect *effect) {
    SlotDepartureEvent *details = &effect->departure;

    if (effect->event == EVENT_DESTROYED) {
        if (Ov002_FindInGrave(1 - effect->player, details->copy) >= 0) {
            Ov002_QueueMoveCopyGraveToDeck(1 - effect->player, details->copy, 1);
        }
    }
    return 0;
}
