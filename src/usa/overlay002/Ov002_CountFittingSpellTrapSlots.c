#include "../game/ov002_chain.h"

int Ov002_CountFittingSpellTrapSlots(Ov002Effect *effect) {
    int count = 0;
    Ov002EffectRecord *record;
    int player;
    int slot;

    record = Ov002_FindEffectRecord(effect);
    player = count;
    EFFECTS.recheckingSlot = player;
    if (record != 0 && record->fitsSlot != 0) {
        do {
            for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
                if (record->fitsSlot(effect, player, slot) != 0) {
                    count++;
                }
            }
            player++;
        } while (player < 2);
    }
    return count;
}
