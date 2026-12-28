#include "../game/ov002_ai.h"

extern int Ov002_CountInHandAtOrAboveLevel(int player, int level);

int Ov002_AiUsesAnte(Ov002Effect *effect) {
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 5) > 0;
}
