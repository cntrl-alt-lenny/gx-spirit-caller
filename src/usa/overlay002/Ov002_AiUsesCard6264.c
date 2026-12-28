#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);

int Ov002_AiUsesCard6264(Ov002Effect *effect) {
    return Ov002_CountMonsters(1 - effect->player) >= 2;
}
