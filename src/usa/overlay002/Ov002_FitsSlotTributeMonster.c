#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotTributeMonster(Ov002Effect *effect, int player, int slot) {
    return Ov002_CanTribute(effect->player, player, slot) != 0;
}
