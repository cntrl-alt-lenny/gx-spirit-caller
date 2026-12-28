#include "../game/ov002_effect_steps.h"

extern void Ov002_TributeOwnSlot(int bit0, int fld5);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_StartTributeSelfOrClearEffect(Ov002Effect *effect) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        Ov002_TributeOwnSlot(effect->player, effect->slot);
    } else {
        Ov002_QueueRemoveSlotEffect(effect->player, PLAYER_EFFECTS, effect->id, 0);
    }
    return 1;
}
