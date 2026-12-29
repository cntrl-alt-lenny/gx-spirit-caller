#include "../game/ov002_ai.h"

int Ov002_AiRepliesWithXingZhenHu(Ov002Effect *effect) {
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) >= 2;
}
