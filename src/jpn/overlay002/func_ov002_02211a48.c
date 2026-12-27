#include "../game/ov002_effect_steps.h"

extern int Ov002_QueueMoveCopyGraveToDeck(unsigned int player, unsigned int copy,
        unsigned int flag);

int func_ov002_02211a48(Ov002Effect *effect) {
    Ov002_QueueMoveCopyGraveToDeck(effect->player, effect->copy, 1);
    return 0;
}
