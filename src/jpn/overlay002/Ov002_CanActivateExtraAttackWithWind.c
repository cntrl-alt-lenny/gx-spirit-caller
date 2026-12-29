#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateExtraAttackWithWind(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CountFaceUpMonstersOfAttribute(0, 6) != 0 || Ov002_CountFaceUpMonstersOfAttribute(1,
            6) != 0) {
        return Ov002_CanActivateExtraAttack(effect, context);
    }
    return 0;
}
