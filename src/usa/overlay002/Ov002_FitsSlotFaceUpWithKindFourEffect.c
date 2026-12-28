#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);

int Ov002_FitsSlotFaceUpWithKindFourEffect(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    return Ov002_SlotHasEffectKind(player, slot, effect->id, 4) != 0;
}
