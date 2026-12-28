#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCards(int cardId);
extern int Ov002_ResolveSpecialSummonFromHand(Ov002Effect *effect, Ov002Effect *previous);

/* Needs a face-up card 0x128b, except under event 35. */
int Ov002_ResolveTheFluteOfSummoningDragon(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCards(0x128b) == 0) {
            return 0;
        }
    }
    return Ov002_ResolveSpecialSummonFromHand(effect, previous);
}
