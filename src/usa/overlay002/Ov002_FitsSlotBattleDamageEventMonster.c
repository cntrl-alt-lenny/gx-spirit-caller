#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_FitsSlotBattleDamageEventMonster(Ov002Effect *effect, unsigned int player,
        unsigned int targetSlot) {
    DamageEvent *damage = (DamageEvent *)&effect->value;
    Ov002CardWord *slot;

    if ((int)targetSlot >= MONSTER_SLOTS) {
        return 0;
    }
    slot = &SLOT(player, targetSlot).card;
    if (slot->id == 0) {
        return 0;
    }
    if (effect->event == EVENT_DAMAGE && damage->bits.source == player &&
            damage->bits.slot == targetSlot) {
        return 1;
    }
    return 0;
}
