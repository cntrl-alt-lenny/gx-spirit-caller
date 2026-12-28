#include "../game/ov002_chain.h"

extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);

int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);

    if (record == 0 || record->fitsSlot == 0) {
        return -1;
    }
    return Ov002_GetSlotMaskWhere(effect, record->fitsSlot);
}
