#include "../game/ov002_chain.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Needs an unused Normal Summon and a free monster zone; from the hand, a spell zone too. */
int Ov002_CanActivateCocoonOfEvolution(Ov002Effect *effect) {
    if ((SLOT(effect->player, PLAYER_EFFECTS).flags >> PLAYER_SUMMON_USED_BIT) & 1) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (effect->slot > FIELD_SLOT) {
        if (Ov002_FindFreeSpellZone(effect->player) < 0) {
            return 0;
        }
    }
    return 1;
}
