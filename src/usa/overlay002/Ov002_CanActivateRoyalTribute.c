#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountMonstersInHand(int player);

int Ov002_CanActivateRoyalTribute(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCardsOf(effect->player, NECROVALLEY) == 0) {
            return 0;
        }
    }
    if (DUEL.players[(1 - effect->player) & 1].handCount != 0) {
        return 1;
    }
    return Ov002_CountMonstersInHand(effect->player) != 0;
}
