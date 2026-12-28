#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountSpellsAndTraps(int a);

int Ov002_AiUsesInfernoFireBlast(Ov002Effect *effect) {
    if (DUEL.players[(1 - effect->player) & 1].lifePoints <= 0x960) {
        return 1;
    }
    if (Ov002_CountInHand(effect->player, RED_EYES_DARKNESS_DRAGON) != 0) {
        return 1;
    }
    return Ov002_CountSpellsAndTraps(1 - effect->player) > 0;
}
