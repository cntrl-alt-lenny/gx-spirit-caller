#include "../game/ov002_chain.h"

int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);

    if (record != 0 && record->fitsSlot != 0) {
        EFFECTS.recheckingSlot = 0;
        if (((SLOT(player, slot).flags >> 2) & 1) == 0) {
            return record->fitsSlot(effect, player, slot);
        }
        return 0;
    }
    return 1;
}
