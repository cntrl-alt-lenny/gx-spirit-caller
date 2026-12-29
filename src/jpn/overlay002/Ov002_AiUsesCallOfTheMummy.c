#include "../game/ov002_ai.h"

int Ov002_AiUsesCallOfTheMummy(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category != 0) {
        return 1;
    }
    return Ov002_AiAcceptsFieldDuplicate(effect, previous);
}
