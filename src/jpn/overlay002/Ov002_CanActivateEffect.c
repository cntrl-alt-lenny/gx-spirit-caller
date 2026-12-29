#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

/* A result above one accepts immediately. One still requires a valid target if tested. */
int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context) {
    Ov002EffectRecord *record;
    void *saved;
    int player, slot;

    record = Ov002_FindEffectRecord(effect);
    if (record != 0) {
        saved = EFFECTS.effect;

        if (record->canActivate != 0) {
            int decision;
            EFFECTS.effect = effect;
            decision = record->canActivate(effect, context);
            EFFECTS.effect = saved;
            if (decision == 0) {
                return 0;
            }
            if (decision > 1) {
                return 1;
            }
        }

        EFFECTS.recheckingSlot = 0;
        if (record->fitsSlot != 0) {
            EFFECTS.effect = effect;
            player = 0;
            do {
                char *row = (char *)&DUEL.players[player & 1];
                slot = 0;
                do {
                    if (!((CURSOR_SLOT(row).flags >> 2) & 1)) {
                        if (record->fitsSlot(effect, player, slot) != 0) {
                            EFFECTS.effect = saved;
                            return 1;
                        }
                    }
                    slot++;
                    row += sizeof(Ov002Slot);
                } while (slot <= FIELD_SLOT);
                player++;
            } while (player < 2);

            EFFECTS.effect = saved;
            return 0;
        }
    }
    return 1;
}
