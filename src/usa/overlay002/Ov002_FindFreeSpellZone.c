#include "game/ov002_ai_cards.h"
#include "../game/ov002_tables.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FindFreeSpellZone(int player) {
    int v;
    const int *table;
    int i;
    if (Ov002_CountActiveCards(SPATIAL_COLLAPSE) != 0) {
        if (Ov002_CountFieldCardsIncludingBattle(player) >= 5) {
            return -1;
        }
    }
    table = gOv002_SpellZoneSearchOrder;
    for (i = 0; i < 5; i++) {
        v = table[i];
        if (Ov002_IsZoneEmptyAndUsable(player, v + 5) != 0) {
            return v + 5;
        }
    }
    return -1;
}
