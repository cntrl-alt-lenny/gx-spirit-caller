#include "../game/ov002_effect_steps.h"

extern int Ov002_ChooseEquipTarget(void *effect, int previous);

int func_ov002_02243184(Ov002Effect *effect, int previous) {
    if (effect->slot > LAST_MONSTER_SLOT) {
        return 1;
    }
    return Ov002_ChooseEquipTarget(effect, previous);
}
