#include "game/ov002_effects.h"
#include "game/ov002_chain.h"
#include "game/card_text.h"
#include "game/ov002_slot_stats.h"

extern unsigned int Card_GetType(int id);

/* Mask bit 0 excludes sources on the same side, bit 1 those on the other side. */
int Ov002_CountMatchingLinks(
        int player, int index, int sourceId, int requireEnabled, int spellMask, int trapMask) {
    int count = 0;

    while (index != 0) {
        Ov002Node *node = &DUEL.nodes[index];
        int sourcePlayer, sourceSlot, cardId, sideMask;

        index = node->next;

        if (node->kind < FIRST_LINK_KIND || node->kind > 11) {
            continue;
        }

        sourcePlayer = node->source & 0xff;
        sourceSlot = (node->source >> 8) & 0xff;
        cardId = Ov002_GetSlotCardId(sourcePlayer, sourceSlot);
        if (cardId != sourceId) {
            continue;
        }
        if (DUEL.leavingSlots & (1 << (sourceSlot + sourcePlayer * 16))) {
            continue;
        }
        if (requireEnabled) {
            Ov002Slot *source = &SLOT(sourcePlayer, sourceSlot);
            if ((source->flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) {
                continue;
            }
        }

        sideMask = (player != sourcePlayer) + 1;

        if ((spellMask & sideMask) > 0) {
            int type = Card_GetType(cardId);
            if (type == CARD_TYPE_SPELL) {
                continue;
            }
            if (sourceSlot >= FIRST_BACK_ROW && sourceSlot <= FIELD_SLOT) {
                if (Card_IsMonster(cardId) != 0) {
                    continue;
                }
            }
        }
        if ((trapMask & sideMask) > 0) {
            int type = Card_GetType(cardId);
            if (type == CARD_TYPE_TRAP) {
                continue;
            }
        }
        count++;
    }
    return count;
}
