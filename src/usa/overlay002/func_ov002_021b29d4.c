#include "../game/ov002_effects.h"
#include "game/card_ids.h"

void Ov002_ClearBattleEffects(void) {
    int player, slot;

    for (player = 0; player < 2; player++) {
        Ov002Player *row = &DUEL.players[player & 1];
        for (slot = 0; slot <= PLAYER_EFFECTS; slot++) {
            int index, next;
            if (slot != PLAYER_EFFECTS && row->slots[slot].card.id == 0) {
                continue;
            }
            index = row->slots[slot].chain;
            if (index == 0) {
                continue;
            }
            do {
                Ov002Node *node = &DUEL.nodes[index];
                next = node->next;
                if (node->kind == 4) {
                    Ov002_DeleteEffectNode(index);
                } else if (node->kind >= FIRST_LINK_KIND) {
                    int sourcePlayer = (unsigned char)node->source;
                    int sourceSlot = (node->source >> 8) & 0xff;
                    int card = SLOT(sourcePlayer, sourceSlot).card.id;
                    switch (card) {
                    case ASTRAL_BARRIER:
                    case TOON_DEFENSE:
                        Ov002_DeleteEffectNode(index);
                        break;
                    }
                }
                index = next;
            } while (next != 0);
        }
    }
}
