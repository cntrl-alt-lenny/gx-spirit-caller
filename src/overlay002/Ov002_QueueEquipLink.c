#include "game/ov002_effects.h"
#include "game/ov002_queue.h"

/* The definition takes u16; declared with int, as the original call does not narrow the values. */
extern void Ov002_QueueLinkSlots(int player, int packedSource, int packedTarget, int kind);

/* Queues the link of an Equip Card (source) to a monster (target), each player | slot << 8. */
void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget) {
    Ov002_QueueLinkSlots(player, packedSource, packedTarget, EQUIPMENT_LINK);
}
