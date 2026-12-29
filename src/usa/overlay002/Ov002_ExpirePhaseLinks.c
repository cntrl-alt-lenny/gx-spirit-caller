#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"

void Ov002_ExpirePhaseLinks(void) {
    int index;
    Ov002Node *node = &DUEL.nodes[1];

    for (index = 1; index < OV002_NODE_COUNT; index++, node++) {
        if (node->kind == 8) {
            int sourcePlayer = (unsigned char)node->source;
            int sourceSlot = (node->source >> 8) & 0xff;
            unsigned int card = SLOT(sourcePlayer, sourceSlot).card.id;
            switch (card) {
            case ASURA_PRIEST:
            case 0x1644:
            case MOKEY_MOKEY_SMACKDOWN:
            case ELEMENTAL_HERO_WILDEDGE:
            case CHIMERATECH_OVERDRAGON:
            case ULTIMATE_TYRANNO:
                Ov002_DeleteEffectNode(index);
                break;
            }
        }
    }
}
