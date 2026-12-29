#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

/* Event 35 needs two free monster zones and returns 2 on success. */
int Ov002_CanActivateMultiplicationOfAnts(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, ARMY_ANT_TOKEN) == 0) {
        return 0;
    }
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFreeMonsterZonesFor(effect, effect->player) < 2) {
            return 0;
        }
        return 2;
    }
    return 1;
}
