#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);

int Ov002_AiUsesShareThePain(Ov002Effect *effect) {
    int n = Ov002_CountMonsters(1 - effect->player);

    return n < Ov002_CountMonsters(effect->player);
}
