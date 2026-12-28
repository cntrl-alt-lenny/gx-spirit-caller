#include "../game/ov002_field.h"
#include "game/ov002_ai_cards.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern u32 Card_GetAttribute(int id);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);
extern void Ov002_QueueUpdateEffectNode(int player, int slot, int node, u16 kind, u16 value);

/* Each link on the slot whose source card gives control of the monster (Snatch Steal and the like)
 * gets a queued update that makes it a node of kind 5, holding the player who is to control it. */
void Ov002_ConvertControlLinks(int player, int slot) {
    int current = DUEL.players[player & 1].slots[slot].chain;
    Ov002Node *node;
    int next;
    int sourcePlayer, sourceSlot;
    int controller;

    if (current == 0) {
        return;
    }
    do {
        node = &DUEL.nodes[current];
        sourceSlot = (node->source >> 8) & 255;
        next = node->next;
        sourcePlayer = node->source & 255;
        if (node->kind == 6 || node->kind == 7 || node->kind == 10) {
            if (DUEL.players[sourcePlayer & 1].slots[sourceSlot].card.id != 0 &&
                    DUEL.players[sourcePlayer & 1].slots[sourceSlot].faceUp != 0 &&
                    !((DUEL.players[sourcePlayer & 1].slots[sourceSlot].flags >> 6) & 1)) {
                controller = -1;
                switch (Ov002_GetSlotCardId(sourcePlayer, sourceSlot)) {
                case SNATCH_STEAL:
                case DARK_NECROFEAR:
                case FALLING_DOWN:
                case 0x1877:
                case 0x1a9c:
                    controller = sourcePlayer;
                    break;
                case 0x13ea:
                    controller = DUEL.players[sourcePlayer & 1].slots[sourceSlot].counter;
                    break;
                case 0x18bf:
                case 0x18c0:
                case 0x18c1:
                case 0x18c2:
                    if (Ov002_SlotHasAttribute(player, slot,
                                Card_GetAttribute(Ov002_GetSlotCardId(sourcePlayer,
                                        sourceSlot))) != 0) {
                        controller = node->value & 1;
                    }
                    break;
                }
                if (controller >= 0) {
                    Ov002_QueueUpdateEffectNode(player, slot, current, 5, (u16)controller);
                }
            }
        }
        current = next;
    } while (next != 0);
}
