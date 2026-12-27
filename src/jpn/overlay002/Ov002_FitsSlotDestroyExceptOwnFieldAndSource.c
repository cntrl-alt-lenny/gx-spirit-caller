#include "../game/ov002_effect_steps.h"

extern int Ov002_IsOtherCardOutsideOwnFieldZone(void *self, int player, int idx);

int Ov002_FitsSlotDestroyExceptOwnFieldAndSource(Ov002Effect *effect, int player, int slot) {
    if (Ov002_IsOtherCardOutsideOwnFieldZone(effect, player, slot) == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(effect, player, slot, 0) != 0;
}
