#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

int Ov002_CountFittingMonsterSlots(void *effect) {
    int count = 0;
    const CardEffect *record = Ov002_FindEffectRecord(effect);

    EFFECTS.recheckingSlot = 0;
    if (record != 0 && record->fitsSlot != 0) {
        int player;
        for (player = 0; player < 2; player++) {
            int slot;
            for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                if ((SLOT(player, slot).flags >> 2) & 1) {
                    continue;
                }
                if (record->fitsSlot(effect, player, slot) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
