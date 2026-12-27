#include "../game/ov002_chain.h"

extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);

int Ov002_GetFittingSlotsInCurrentMode(int effect) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord((void *)effect);

    if (record == 0 || record->fitsSlot == 0) {
        return -1;
    }
    return Ov002_GetSlotMaskWhere((void *)effect, record->fitsSlot);
}
