#include "../game/ov002_ai.h"

int Ov002_AiRepliesToOpposingLink(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    return previous->player != effect->player;
}
