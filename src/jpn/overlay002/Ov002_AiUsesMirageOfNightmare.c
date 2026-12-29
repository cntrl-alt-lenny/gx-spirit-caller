#include "../game/ov002_ai.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiUsesMirageOfNightmare(Ov002Effect *effect) {
    return Ov002_CountHandExceptSource(effect, effect->player) < 2;
}
