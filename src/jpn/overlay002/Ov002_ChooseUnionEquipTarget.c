#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseUnionEquipTarget(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->slot > LAST_MONSTER_SLOT) {
        return 1;
    }
    return Ov002_ChooseEquipTarget(effect, previous);
}
