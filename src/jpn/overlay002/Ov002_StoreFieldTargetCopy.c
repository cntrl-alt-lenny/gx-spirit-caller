#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"

void Ov002_StoreFieldTargetCopy(Ov002Effect *effect, unsigned int side, unsigned int slot) {
    Ov002PackedTarget entry;
    Ov002Player *table = &gOv002_Duel.players[side & 1];

    entry.player = (u16)side;
    entry.slot = (u16)slot;
    entry.copy = (u16)(table->slots[slot].card.index * 2 + table->slots[slot].card.player);
    entry.state = gOv002_Duel.records[entry.copy].count;
    {
        unsigned int index = effect->choiceCount;
        effect->choiceCount = (u16)(effect->choiceCount + 1);
        effect->packedTargets[index] = entry;
    }
}
