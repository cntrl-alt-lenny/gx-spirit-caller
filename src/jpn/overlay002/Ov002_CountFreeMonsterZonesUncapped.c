#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CountFreeMonsterZonesUncapped(int player) {
    int i;
    int count = 0;
    for (i = 0; i < 5; i++) {
        if (Ov002_IsZoneFreeIncludingBattle(player, i)) {
            count++;
        }
    }
    return count;
}
