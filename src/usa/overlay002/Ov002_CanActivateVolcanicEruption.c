#include "../game/ov002_chain.h"
#include "game/ov002_extra_cards.h"

extern int Ov002_CountFaceUpSlotMatches(int player, int cardId);

/* Needs the player's own End Phase and a face-up Jurassic World on their side. */
int Ov002_CanActivateVolcanicEruption(Ov002Effect *effect) {
    if (DUEL.turnPlayer != effect->player) {
        return 0;
    }
    if (DUEL.phase != END_PHASE) {
        return 0;
    }
    return Ov002_CountFaceUpSlotMatches(effect->player, JURASSIC_WORLD) > 0 ? 1 : 0;
}
