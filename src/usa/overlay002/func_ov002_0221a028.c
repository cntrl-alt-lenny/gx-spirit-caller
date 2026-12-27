#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetPlayerFlag(unsigned int player, unsigned int bit, unsigned int enabled);

int func_ov002_0221a028(Ov002Effect *effect) {
    Ov002_QueueSetPlayerFlag(1 - effect->player, 0, 1);
    return 0;
}
