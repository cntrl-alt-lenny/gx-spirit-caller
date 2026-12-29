#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"

void Ov002_ExpireTurnEffects(void) {
    int index, player, slot, otherSlot;
    Ov002Node *node = &DUEL.nodes[1];

    for (index = 1; index < OV002_NODE_COUNT; index++, node++) {
        switch (node->kind) {
        case 1:
        case 2:
            if (node->parameter) {
                node->parameter = (u16)(node->parameter - 1);
            } else {
                Ov002_DeleteEffectNode(index);
            }
            break;
        case 7:
            switch (DUEL.players[(u8)node->source & 1].slots[(u8)(node->source >> 8)].card.id) {
            case WEAPON_CHANGE:
                if (DUEL.turnCount > node->value) {
                    Ov002_DeleteEffectNode(index);
                }
                break;
            }
            break;
        }
    }
    for (player = 0; player < 2; player++) {
        for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
            if (SLOT(player, slot).card.id == ANTI_SPELL_FRAGRANCE) {
                Ov002Player *otherRow = &DUEL.players[(1 - DUEL.turnPlayer) & 1];
                for (otherSlot = FIRST_BACK_ROW; otherSlot <= FIELD_SLOT; otherSlot++) {
                    if (otherRow->slots[otherSlot].card.id) {
                        Ov002_RemoveLinksBySource(
                                otherRow->slots[otherSlot].chain, (u8)player | ((u8)slot << 8), 1);
                    }
                }
            }
        }
    }
}
