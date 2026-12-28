#include "../game/ov002_turn.h"

extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);

int Ov002_HasFreeOrTributableMonsterZone(int player, int useGeneralTributeCheck) {
    int slot;

    if (Ov002_FindFreeMonsterZone(player) >= 0) {
        return 1;
    }

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
        int canTribute;
        if (useGeneralTributeCheck > 0) {
            canTribute = Ov002_CanTribute(player, player, slot);
        } else {
            canTribute = Ov002_CanTributeForSummon(player, player, slot);
        }

        if (canTribute != 0) {
            if (Ov002_IsZoneUsable(player, slot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
