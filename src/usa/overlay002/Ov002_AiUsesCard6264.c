#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesCard6264(Ov002Effect *effect) {
    return Ov002_CountMonsters(1 - effect->player) >= 2;
}
