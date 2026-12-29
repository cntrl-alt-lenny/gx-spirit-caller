#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

int Ov002_AiUsesFinalDestiny(Ov002Effect *effect) {
    return Ov002_AiCompareBoards(effect->player) < 0;
}
