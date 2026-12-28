#include "../game/ov002_effect_steps.h"

extern int Ov002_ChooseEquipTarget(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ChooseUnionEquipTarget(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->slot > LAST_MONSTER_SLOT) {
        return 1;
    }
    return Ov002_ChooseEquipTarget(effect, previous);
}
