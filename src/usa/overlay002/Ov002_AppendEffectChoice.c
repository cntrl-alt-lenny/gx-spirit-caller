/* Plain choices advance independently of the number of displayed targets. */
#include "../game/ov002_chain.h"

void Ov002_AppendEffectChoice(Ov002Effect *effect, u16 value) {
    unsigned int index = effect->choiceCount;

    effect->choiceCount++;
    effect->targets[index] = value;
}
