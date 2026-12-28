#include "../game/ov002_chain.h"

extern void Ov002_QueueGainLifePoints(int side, int amount);

/* A callback for Ov002_FindSlotNodeWhere; `context` is the effect. For each node of effect 0x14c0
 * whose parameter is 0, the effect's player gains half the node's value. */
int Ov002_QueueHalfLifeGainFrom14C0Node(Ov002Node *node, void *context) {
    /* Nested tests keep the original branches. */
    if (node->effectId == 0x14c0) {
        if (node->parameter == 0) {
            Ov002_QueueGainLifePoints(((Ov002Effect *)context)->player, (u32)node->value >> 1);
        }
    }
    return 0;
}
