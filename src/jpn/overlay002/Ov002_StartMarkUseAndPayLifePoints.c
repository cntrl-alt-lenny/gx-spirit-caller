#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_StartPayLifePoints(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartMarkUseAndPayLifePoints(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    return Ov002_StartPayLifePoints(effect, previous);
}
