/* Ov002_AppendEffectChoice: puts value into the effect's targets at index unk7 and adds one
 * to unk7. targetCount, in the same halfword, is left untouched. */
#include "../game/ov002_chain.h"

void Ov002_AppendEffectChoice(Ov002Effect *effect, u16 value) {
    unsigned int idx = effect->unk7;
    effect->unk7 = effect->unk7 + 1;
    effect->targets[idx] = value;
}
