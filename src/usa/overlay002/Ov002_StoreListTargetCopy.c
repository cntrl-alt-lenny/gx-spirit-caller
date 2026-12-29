#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"

void Ov002_StoreListTargetCopy(Ov002Effect *effect, unsigned int side, unsigned int area,
        unsigned int copy) {
    Ov002PackedTarget entry;
    entry.player = (u16)side;
    entry.slot = (u16)area;
    entry.copy = (u16)copy;
    entry.state = 0;
    {
        unsigned int index = effect->choiceCount;
        effect->choiceCount = (u16)(effect->choiceCount + 1);
        effect->packedTargets[index] = entry;
    }
}
