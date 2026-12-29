#include "../game/ov002_battle.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"

/* A zero destroyNext spares the first matching active equip. */
void Ov002_DestroyMatchingEquips(unsigned player, int slot, int cardId, int destroyNext) {
    unsigned index;
    Ov002Node *node;
    int sourcePlayer, sourceSlot;

    index = SLOT(player, slot).chain;
    if (index == 0) {
        return;
    }
    do {
        node = &DUEL.nodes[index];
        index = node->next;
        if (node->kind == 10) {
            sourcePlayer = node->source & 0xff;
            sourceSlot = (node->source >> 8) & 0xff;
            if (Ov002_IsCardActiveAt(sourcePlayer, sourceSlot, cardId) != 0) {
                if (destroyNext != 0) {
                    Ov002_DestroySlotBySourceId(sourcePlayer, sourceSlot, 0, 0);
                } else {
                    destroyNext = 1;
                }
            }
        }
    } while (index != 0);
}
