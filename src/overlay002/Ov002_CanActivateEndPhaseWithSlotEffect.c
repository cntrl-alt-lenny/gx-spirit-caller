#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "game/ov002_activation.h"

/* In the End Phase only while the card's own lasting effect is on its slot. Any other event is
 * always accepted. */
int Ov002_CanActivateEndPhaseWithSlotEffect(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_END_PHASE) {
        return 1;
    }
    return Ov002_CanActivateWithSourceSlotEffect(effect, context);
}
