#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseAttackingSlot(Ov002Effect *effect) {
    Ov002_AddTarget(effect, BATTLE.player, BATTLE.slot);
    return 1;
}
