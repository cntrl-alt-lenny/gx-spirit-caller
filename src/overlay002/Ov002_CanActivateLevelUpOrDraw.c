#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "game/ov002_activation_summon.h"

/* In the Standby Phase the card must be able to level up. Any other event is always accepted. */
int Ov002_CanActivateLevelUpOrDraw(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_STANDBY) {
        return 1;
    }
    return Ov002_CanActivateSendSelfToLevelUp(effect, context);
}
