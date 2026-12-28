#include "../game/ov002_effect_steps.h"

extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);

/* An Ov002SlotTest: a free monster zone other than the one chosen last (effect->unk7 counts the
 * choices). */
int Ov002_FitsFreeZoneExceptLast(Ov002Effect *effect, int player, int slot) {
    u32 count;

    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov002_IsZoneFreeIncludingBattle(player, slot) == 0) {
        return 0;
    }
    count = effect->unk7;
    if (count != 0) {
        u16 zone = (u8)player | ((u8)slot << 8);

        if (effect->targets[count - 1] == zone) {
            return 0;
        }
    }
    return 1;
}
