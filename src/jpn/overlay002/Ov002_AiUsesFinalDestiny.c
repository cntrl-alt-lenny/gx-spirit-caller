#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(unsigned int player);

int Ov002_AiUsesFinalDestiny(Ov002Effect *effect) {
    return Ov002_AiCompareBoards(effect->player) < 0;
}
