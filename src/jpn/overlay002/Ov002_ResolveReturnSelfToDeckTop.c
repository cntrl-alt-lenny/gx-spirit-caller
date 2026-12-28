#include "../game/ov002_effect_steps.h"

extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);

int Ov002_ResolveReturnSelfToDeckTop(Ov002Effect *effect) {
    Ov002_QueueMoveCopyGraveToDeck(effect->player, effect->copy, 1);
    return 0;
}
