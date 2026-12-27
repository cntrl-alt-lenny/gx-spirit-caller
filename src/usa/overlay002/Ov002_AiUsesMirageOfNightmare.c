#include "../game/ov002_ai.h"

extern int Ov002_CountHandExceptSource(Ov002Effect *, unsigned int bit0);

int Ov002_AiUsesMirageOfNightmare(Ov002Effect *effect) {
    return Ov002_CountHandExceptSource(effect, effect->player) < 2;
}
