#include "game/card_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue.h"

/* For each Life Absorbing Machine node with parameter 0, request a gain of half the
 * node's value for the effect's player. Bad Reaction to Simochi can turn it into damage. */
int Ov002_QueueHalfLifeGainFrom14C0Node(Ov002Node *node, void *context) {
    /* Nested tests keep the original branches. */
    if (node->effectId == LIFE_ABSORBING_MACHINE) {
        if (node->parameter == 0) {
            Ov002_QueueGainLifePoints(((Ov002Effect *)context)->player, (u32)node->value >> 1);
        }
    }
    return 0;
}
