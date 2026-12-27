#include "../game/ov002_ai.h"

extern int func_ov002_02281964(int player);

int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous) {
    return func_ov002_02281964(effect->player) != 0;
}
