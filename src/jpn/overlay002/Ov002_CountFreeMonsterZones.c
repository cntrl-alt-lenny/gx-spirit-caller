#include "game/ov002_ai_cards.h"
#include "game/ov002_areas.h"

#define SPATIAL_COLLAPSE_LIMIT 5

extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_CountFreeMonsterZones(int player) {
    int slot;
    int count = 0;
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (Ov002_IsZoneFreeIncludingBattle(player, slot) != 0) {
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
