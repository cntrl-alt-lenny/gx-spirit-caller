#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateUnionOrUnmarkedEquip(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->slot >= MONSTER_SLOTS && Ov002_SlotHasEffect(effect->player, effect->slot,
            0x15d3) == 0) {
        return 2;
    }
    return Ov002_CanActivateUnionEquipOrSummon(effect, context);
}
