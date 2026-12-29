#include "../game/ov002_ai.h"

int Ov002_AiUsesJowgenTheSpiritualist(Ov002Effect *effect) {
    return Ov002_CountFittingSlotsOf(effect, effect->player) == 0;
}
