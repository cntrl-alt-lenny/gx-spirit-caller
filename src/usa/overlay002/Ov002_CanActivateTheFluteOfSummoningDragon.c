#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCards(int cardId);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);

/* Needs card 0x128b face-up (not checked for event 35) and a hand card that can be listed. */
int Ov002_CanActivateTheFluteOfSummoningDragon(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCards(0x128b) == 0) {
            return 0;
        }
    }
    return Ov002_CanActivateSummonFromHandList(effect, context);
}
