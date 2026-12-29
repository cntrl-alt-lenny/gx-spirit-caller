#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"
#include "../game/ov002_target_slot.h"

/* A monster that the effect's player can Tribute. With no free zone left, the Tribute must also
 * make room on that player's own side. */
int Ov002_FitsSlotMagicalDimension(Ov002Effect *effect, int player, int slot) {
    if (Ov002_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return 1;
}
