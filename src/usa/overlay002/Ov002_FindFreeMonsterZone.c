#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FindFreeMonsterZone(int player) {
    if (Ov002_CountFreeMonsterZones(player) == 0) {
        return -1;
    }
    return Ov002_FindFreeMonsterZoneUncapped(player);
}
