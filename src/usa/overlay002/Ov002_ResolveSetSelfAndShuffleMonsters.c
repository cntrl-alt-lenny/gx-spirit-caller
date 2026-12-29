#include "../game/ov002_chain_state.h"
#include "../game/ov002_queue_moves.h"

u32 Ov002_ResolveSetSelfAndShuffleMonsters(Ov002Effect *effect)
{
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        Ov002_TrySetFaceDownDefence(effect, effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        Ov002_QueueShuffleMonsterSlots(effect->player, 0x1f);
        return 0;
    }
    return 0;
}
