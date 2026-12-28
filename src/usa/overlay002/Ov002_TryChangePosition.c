#include "../game/ov002_effect_steps.h"

extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int limit, int self,
        int other);

int Ov002_TryChangePosition(Ov002Effect *effect, int player, int idx, int arg3, int arg4) {
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, idx) != 0)
        return 0;
    return Ov002_QueueChangePosition(player, idx, arg3, arg4, effect->id, player != effect->player);
}
