#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersInGrave(unsigned int player);

int Ov002_AiUsesGravediggerGhoul(Ov002Effect *effect) {
    return Ov002_CountMonstersInGrave(1 - effect->player) >= 2;
}
