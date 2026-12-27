#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotDestroyOtherSetCard(Ov002Effect *effect, int player, int slot) {
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        return 0;
    }
    if (COPY(SLOT(player, slot).card) == effect->copy) {
        return 0;
    }
    if (func_ov002_021c1e10(effect, player, slot) == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(effect, player, slot, 1) != 0;
}
