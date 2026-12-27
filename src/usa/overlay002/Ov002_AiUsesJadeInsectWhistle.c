#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_AiUsesJadeInsectWhistle(Ov002Effect *effect) {
    return Ov002_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, PARASITE_PARACIDE);
}
