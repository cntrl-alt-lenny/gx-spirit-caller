#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivatePhantasmalMartyrs(Ov002Effect *effect) {
    if (!Ov002_CanActivateWithHandSendCost(effect)) {
        return 0;
    }
    if (!Ov002_CanSpecialSummon(effect->player)) {
        return 0;
    }
    if (!Ov002_IsSummonTypeAndAttributeAllowed(effect->player, PHANTASMAL_MARTYR_TOKEN)) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) < 3) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCardsOf(effect->player, URIA_LORD_OF_SEARING_FLAMES) ||
                Ov002_CountFaceUpCardsOf(effect->player, HAMON_LORD_OF_STRIKING_THUNDER)) {
            return 1;
        }
        return 0;
    }
    return 1;
}
