#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanUseBigEvolutionPill(int player, int copy) {
    if (Ov002_CountFreeMonsterZones(player) != 0 && Ov002_GetHandCardLevel(player, copy) >= 5) {
        return Ov002_CountSpellTrapsBelowCounterLimit(player, BIG_EVOLUTION_PILL) > 0;
    }
    return 0;
}
