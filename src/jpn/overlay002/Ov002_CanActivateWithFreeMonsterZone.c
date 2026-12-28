#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateWithFreeMonsterZone(Ov002Effect *effect) {
    return Ov002_CountFreeMonsterZonesFor(effect, effect->player) != 0;
}
