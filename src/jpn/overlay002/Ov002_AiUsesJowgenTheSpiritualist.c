#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, unsigned int player);

int Ov002_AiUsesJowgenTheSpiritualist(Ov002Effect *effect) {
    return Ov002_CountFittingSlotsOf(effect, effect->player) == 0;
}
