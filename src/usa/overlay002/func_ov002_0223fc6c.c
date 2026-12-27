#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void Ov002_AddTarget(int effect, int player, int slot);

int func_ov002_0223fc6c(int effect) {
    Ov002_AddTarget(effect, BATTLE.player, BATTLE.slot);
    return 1;
}
