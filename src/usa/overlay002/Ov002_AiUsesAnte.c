#include "../game/ov002_ai.h"

extern int Ov002_CountInHandAtOrAboveLevel(unsigned int bit0, unsigned int);

int Ov002_AiUsesAnte(Ov002Effect *effect) {
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 5) > 0;
}
