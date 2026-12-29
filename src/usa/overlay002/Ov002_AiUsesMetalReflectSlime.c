#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesMetalReflectSlime(Ov002Effect *effect) {
    return Ov002_AiHasCardInHandOrField(effect->player, METAMORPHOSIS);
}
