#include "../game/ov002_field.h"
#include "game/ov002_ai_cards.h"

#define SPATIAL_COLLAPSE_LIMIT 5    /* cards a player may have on the field under it */

extern int Ov002_IsZoneEmptyAndUsable(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFieldCardsIncludingBattle(int player);

/* Free, usable back-row zones, limited by Spatial Collapse when it is active. */
int Ov002_CountFreeSpellZones(int player) {
    int slot;
    int count = 0;

    for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
        if (Ov002_IsZoneEmptyAndUsable(player, slot) != 0) {
            count++;
        }
    }
    if (Ov002_CountActiveCards(SPATIAL_COLLAPSE) != 0) {
        if (count >= SPATIAL_COLLAPSE_LIMIT - Ov002_CountFieldCardsIncludingBattle(player)) {
            count = SPATIAL_COLLAPSE_LIMIT - Ov002_CountFieldCardsIncludingBattle(player);
        }
        if (count <= 0) {
            count = 0;
        }
    }
    return count;
}
