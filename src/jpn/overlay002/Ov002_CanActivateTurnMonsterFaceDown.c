#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateTurnMonsterFaceDown(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    return Ov002_LacksSetBlockingPlayerEffect(effect->player) != 0;
}
