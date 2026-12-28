#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);

int Ov002_AiRepliesWithCurseOfFiend(Ov002Effect *effect) {
    return Ov002_CountMonsters(effect->player) == 0;
}
