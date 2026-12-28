#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCards(int cardId);

int Ov002_CanActivatePrimalSeed(Ov002Effect *effect) {
    if (DUEL.players[effect->player & 1].removedCount < 2) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCards(BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING) != 0 ||
                Ov002_CountFaceUpCards(CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END) != 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
