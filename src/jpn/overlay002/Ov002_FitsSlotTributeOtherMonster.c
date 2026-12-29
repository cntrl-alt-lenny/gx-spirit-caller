#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotTributeOtherMonster(Ov002Effect *effect, int player, int targetSlot) {
    Ov002CardWord *slot;

    if (Ov002_CanTribute(effect->player, player, targetSlot) == 0) {
        return 0;
    }
    slot = &SLOT(player, targetSlot).card;
    return effect->copy != COPY_AT(slot);
}
