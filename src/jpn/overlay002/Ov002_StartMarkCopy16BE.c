#include "../game/ov002_effect_steps.h"

int Ov002_StartMarkCopy16BE(Ov002Effect *effect) {
    Ov002_QueueAddPlayerEffect(effect->player, 0x16be, 1, effect->copy);
    return 1;
}
