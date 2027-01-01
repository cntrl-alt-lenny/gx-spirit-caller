#include "game/ov002_effect.h"
#include "game/ov002_activation.h"
#include "game/ov002_field.h"

/* Only in the End Phase, and only if the card has something to list. */
int Ov002_CanActivateReturnSoul(Ov002Effect *effect, Ov002Effect *context) {
    if (gOv002_Duel.phase != END_PHASE) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, context);
}
