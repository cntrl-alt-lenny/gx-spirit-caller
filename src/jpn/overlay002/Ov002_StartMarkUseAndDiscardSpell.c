#include "../game/ov002_effect_steps.h"

extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartMarkUseAndDiscardSpell(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_StartMarkOncePerTurn(effect, previous);
    Ov002_RequestDiscardAsCost(effect->player, 1, 0, 1);
    return 1;
}
