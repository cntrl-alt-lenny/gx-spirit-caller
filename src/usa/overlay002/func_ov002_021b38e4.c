#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

extern int Card_IsUnion(int id);

u16 Ov002_FindAttachedUnion(int player, int slot, int requireActive) {
    u16 index = SLOT(player, slot).chain;

    if (index != 0) {
        do {
            Ov002Node *node = &DUEL.nodes[index];
            u16 next = node->next;
            switch (node->kind) {
            case 10:
            case 11: {
                int source = node->source;
                u8 sourcePlayer = source;
                u8 sourceSlot = source >> 8;
                if (Card_IsUnion(SLOT(sourcePlayer, sourceSlot).card.id)) {
                    if (requireActive) {
                        u32 flags = SLOT(sourcePlayer, sourceSlot).flags;
                        u32 faceUp = SLOT(sourcePlayer, sourceSlot).faceUp;
                        if (!(EFFECT_ACTIVE(faceUp, flags))) {
                            index = next;
                            continue;
                        }
                    }
                    return source;
                }
                break;
            }
            }
            index = next;
        } while (index != 0);
    }
    return NO_LINK;
}
