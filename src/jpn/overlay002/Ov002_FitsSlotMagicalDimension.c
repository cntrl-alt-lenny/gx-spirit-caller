#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);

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
