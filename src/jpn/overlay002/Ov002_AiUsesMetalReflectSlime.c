#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_AiHasCardInHandOrField(int player, int cardId);

int Ov002_AiUsesMetalReflectSlime(Ov002Effect *effect) {
    return Ov002_AiHasCardInHandOrField(effect->player, METAMORPHOSIS);
}
