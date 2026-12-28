#include "game/ov002_effect_cards.h"
#include "../game/ov002_field.h"
#include "../game/ov002_summon.h"

#define GATE_GUARDIAN_PARTS 3

typedef struct {
    int values[GATE_GUARDIAN_PARTS];
} PartIds;
extern PartIds gOv002_GateGuardianMaterialIds;     /* the three cards to Tribute */

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);

/* Each part must be a monster the player can Tribute (on the opponent's side only a face-up one),
 * and a Monster Zone must be free or become free. */
int Ov002_CanSummonGateGuardian(int player) {
    int availableZones = Ov002_CountFreeMonsterZones(player);
    PartIds required = gOv002_GateGuardianMaterialIds;
    int i;

    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    for (i = 0; i < GATE_GUARDIAN_PARTS; i++) {
        int id = required.values[i];
        int found = 0;
        int slot;

        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (id == Ov002_GetSlotCardId(player, slot) && Ov002_CanTribute(player, player, slot)) {
                found = 1;
                if (Ov002_IsZoneUsable(player, slot)) {
                    availableZones++;
                }
            }
        }
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (id == Ov002_GetSlotCardId(1 - player, slot) &&
                    Ov002_CanTribute(player, 1 - player, slot) &&
                    SLOT(1 - player, slot).faceUp) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return availableZones != 0;
}
