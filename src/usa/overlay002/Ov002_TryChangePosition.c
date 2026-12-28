#include "../game/ov002_effect_steps.h"

extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind,
        int sourceId, int other);

int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind) {
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov002_QueueChangePosition(player, slot, toggleFace, minFlipKind, effect->id,
            player != effect->player);
}
