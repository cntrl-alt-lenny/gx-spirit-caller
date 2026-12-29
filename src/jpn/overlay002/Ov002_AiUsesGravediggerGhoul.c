#include "../game/ov002_ai.h"
#include "../game/ov002_card_search.h"

int Ov002_AiUsesGravediggerGhoul(Ov002Effect *effect) {
    return Ov002_CountMonstersInGrave(1 - effect->player) >= 2;
}
