#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"

int Ov002_EffectStillFitsSlot(int effect, int player, int slot) {
    Ov002EffectRecord *record = Ov002_FindEffectRecord((Ov002Effect *)effect);
    int fits = 1;

    if (record != 0 && record->fitsSlot != 0) {
        EFFECTS.recheckingSlot = 1;
        if ((FLAGS(PLAYER_OFFSET(player), slot) >> 2) & 1) {
            fits = 0;
        } else {
            fits = record->fitsSlot((void *)effect, player, slot);
        }
    }
    EFFECTS.recheckingSlot = 0;
    return fits;
}
