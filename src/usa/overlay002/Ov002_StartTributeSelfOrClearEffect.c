#include "../game/ov002_effect_steps.h"

extern void func_ov002_021dea38(int bit0, int fld5);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_StartTributeSelfOrClearEffect(Ov002Effect *effect) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        func_ov002_021dea38(effect->player, effect->slot);
    } else {
        Ov002_QueueRemoveSlotEffect(effect->player, PLAYER_EFFECTS, effect->id, 0);
    }
    return 1;
}
