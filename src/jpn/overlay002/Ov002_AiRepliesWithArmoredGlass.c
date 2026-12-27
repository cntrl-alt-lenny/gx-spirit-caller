#include "../game/ov002_ai.h"

int Ov002_AiRepliesWithArmoredGlass(Ov002Effect *effect) {
    return effect->player != (effect->value & 0xff);
}
