#include "game/ov002_effect.h"
#include "game/ov002_field_counts.h"
#include "game/ov002_slot_stats.h"
#include "game/ov002_summon_rules.h"

/* A monster the player can tribute. Without a free monster zone it must be the player's own, in a
 * zone that can be used again. For EVENT_USE_SPELL_TRAP_TABLE every slot fits. */
int Ov002_FitsSlotTributeDoll(Ov002Effect *effect, int side, int slot)
{
    int player;

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }

    player = effect->player;
    if (Ov002_CanTribute(player, side, slot) == 0) {
        return 0;
    }

    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != side) {
            return 0;
        }
        if (Ov002_IsZoneUsable(side, slot) == 0) {
            return 0;
        }
    }
    return 1;
}
