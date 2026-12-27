#include "../game/ov002_chain.h"

int Ov002_CountFittingSlotsOf(int effect, int player) {
    int count = 0;
    Ov002EffectRecord *record;
    int slot;

    record = Ov002_FindEffectRecord((Ov002Effect *)effect);
    EFFECTS.recheckingSlot = 0;
    slot = 0;
    if (record != 0 && record->fitsSlot != 0) {
        for (; slot <= FIELD_SLOT; slot++) {
            if (((SLOT(player, slot).flags >> 2) & 1) == 0) {
                if (record->fitsSlot((void *)effect, player, slot) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
