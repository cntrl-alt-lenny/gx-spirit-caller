#include "../game/ov002_chain.h"

extern int func_ov002_022219c8(Ov002Node *node, void *context);
extern Ov002Node *Ov002_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov002Node *, void *), void *context);

int Ov002_ResolveLifeAbsorbingMachine(Ov002Effect *effect) {
    Ov002_FindSlotNodeWhere(effect->player, PLAYER_EFFECTS, func_ov002_022219c8, effect);
    return 0;
}
