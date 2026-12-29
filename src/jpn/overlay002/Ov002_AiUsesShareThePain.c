#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesShareThePain(Ov002Effect *effect) {
    int n = Ov002_CountMonsters(1 - effect->player);

    return n < Ov002_CountMonsters(effect->player);
}
