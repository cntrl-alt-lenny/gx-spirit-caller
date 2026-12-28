#include "../game/ov002_effect_steps.h"

extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);

/* A free monster zone of either player whose number is one off that of the first target's slot. */
int Ov002_FitsZoneBesideFirstTarget(Ov002Effect *effect, int player, int slot) {
    int target = Ov002_GetTargetSlot(effect, 0);
    int targetSlot = (u8)((u16)target >> 8);

    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (slot == targetSlot - 1 || slot == targetSlot + 1) {
        if (Ov002_IsZoneFreeIncludingBattle(player, slot) == 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}
