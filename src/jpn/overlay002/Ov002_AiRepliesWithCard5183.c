#include "../game/ov002_ai.h"

extern int Ov002_CanEffectDestroyMonster(Ov002Effect *effect);

int Ov002_AiRepliesWithCard5183(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    return Ov002_CanEffectDestroyMonster(previous) != 0;
}
