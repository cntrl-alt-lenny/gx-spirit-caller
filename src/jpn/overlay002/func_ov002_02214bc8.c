#include "../game/ov002_effect_steps.h"

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov002_ResolveTurnSelfToDefence(Ov002Effect *effect) {
    int player = effect->player;
    int row = effect->slot;

    if (effect->copy != COPY(SLOT(player, row).card)) {
        return 0;
    }
    if (SLOT(player, row).faceUp == 0) {
        return 0;
    }
    if (SLOT(player, row).value == 0) {
        Ov002_TryChangePosition(effect, player, row, 0, 1);
    }
    return 0;
}
