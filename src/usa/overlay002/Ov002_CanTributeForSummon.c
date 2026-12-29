#include "game/ov002_effect_cards.h"
#include "../game/ov002_field.h"
#include "game/card_ids.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

/* Ov002_CanTribute for a summon: some cards can never be used this way, two only in some
 * states. */
int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot) {
    switch (Ov002_GetSlotCardId(slotPlayer, slot)) {
    case ARMY_ANT_TOKEN:
    case KURIBOH_TOKEN:
    case SHEEP_TOKEN:
    case SHEEP_TOKEN_154F:
    case SHEEP_TOKEN_1550:
    case SHEEP_TOKEN_1551:
    case OJAMA_TOKEN_1670:
    case OJAMA_TOKEN_1671:
    case OJAMA_TOKEN_1672:
        return 0;
    case FLUFFY_TOKEN:
        if ((SLOT(slotPlayer, slot).flags >> 18) & 1) {
            return 0;
        }
        break;
    case 0x1836:
        if (EFFECT_ACTIVE(SLOT(slotPlayer, slot).faceUp, SLOT(slotPlayer, slot).flags)) {
            return 0;
        }
        break;
    }
    return Ov002_CanTribute(player, slotPlayer, slot);
}
