#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_slot_effects.h"

int Ov002_AiUsesJadeInsectWhistle(Ov002Effect *effect) {
    return Ov002_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, PARASITE_PARACIDE);
}
