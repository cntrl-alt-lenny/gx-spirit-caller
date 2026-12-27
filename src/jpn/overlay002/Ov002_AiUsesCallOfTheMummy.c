#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesCallOfTheMummy(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category != 0) {
        return 1;
    }
    return Ov002_AiAcceptsFieldDuplicate(effect, previous);
}
