#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

int Ov002_CountFittingSlots(Ov002Effect *effect) {
    int count = 0;
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);
    int player;

    EFFECTS.recheckingSlot = 0;

    if (record == 0 || record->fitsSlot == 0) {
        goto ret;
    }

    for (player = 0; player < 2; player++) {
        int slot;
        char *row = (char *)&DUEL.players[player & 1];
        for (slot = 0; slot <= FIELD_SLOT; slot++, row += sizeof(Ov002Slot)) {
            unsigned int flags = CURSOR_SLOT(row).flags;
            if ((flags >> 2) & 1) {
                continue;
            }
            if (record->fitsSlot(effect, player, slot) != 0) {
                count++;
            }
        }
    }
ret:
    return count;
}
