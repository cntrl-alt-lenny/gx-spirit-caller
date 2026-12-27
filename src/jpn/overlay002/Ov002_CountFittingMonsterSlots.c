#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

int Ov002_CountFittingMonsterSlots(void *effect) {
    int count = 0;
    Ov002EffectRecord *record = Ov002_FindEffectRecord(effect);

    EFFECTS.recheckingSlot = 0;
    if (record == 0 || record->fitsSlot == 0) {
        goto ret;
    }
    {
        int player;
        for (player = 0; player < 2; player++) {
            int slot = 0;
            char *row = (char *)&DUEL.players[player & 1];
            for (; slot <= LAST_MONSTER_SLOT; slot++, row += sizeof(Ov002Slot)) {
                unsigned int flags = CURSOR_SLOT(row).flags;
                if (((flags >> 2) & 1) == 0) {
                    Ov002SlotTest test = record->fitsSlot;
                    if (test(effect, player, slot) != 0) {
                        count++;
                    }
                }
            }
        }
    }
ret:
    return count;
}
