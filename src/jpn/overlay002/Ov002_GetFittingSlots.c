#include "../game/ov002_chain.h"

extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);

int Ov002_GetFittingSlots(void *effect) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);
    int result;

    if (record == 0 || record->fitsSlot == 0) {
        return -1;
    }
    EFFECTS.recheckingSlot = 1;
    result = Ov002_GetSlotMaskWhere(effect, record->fitsSlot);
    EFFECTS.recheckingSlot = 0;
    return result;
}
