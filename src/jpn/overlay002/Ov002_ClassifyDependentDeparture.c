#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);

/* Keep the full-width source bitfield for the original load. */
typedef struct {
    u16 source : 16;
    u16 kind : 4;
    u16 : 12;
} DepartureLink;

int Ov002_ClassifyDependentDeparture(DepartureLink *node, int enabled, int modeBit24) {
    int source = node->source;
    int sourcePlayer = source & 0xff;
    int sourceSlot = (source >> 8) & 0xff;

    switch (node->kind) {
    case 10:
    case 11:
    case 12:
    case 13:
        if (SLOT(sourcePlayer, sourceSlot).card.id != 0) {
            return 1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        switch (Ov002_GetSlotCardId(sourcePlayer, sourceSlot)) {
        case SPELLBINDING_CIRCLE:
        case CALL_OF_THE_HAUNTED:
        case SOUL_RESURRECTION:
        case SHATTERED_AXE:
        case MIRACULOUS_DESCENT:
        case FUTURE_FUSION:
        case FOSSIL_EXCAVATION:
        case 0x1a9c:
            if (!((SLOT(sourcePlayer, sourceSlot).flags >> 6) & 1)) {
                return enabled;
            }
            break;
        case 0x1602:
            return enabled && modeBit24;
        case 0x19ed:
            return 2;
        case SHADOW_SPELL:
        case MASK_OF_DISPEL:
        case NIGHTMARE_WHEEL:
        case GRADIUS_OPTION:
        case BATTLE_SCARRED:
        case RARE_METALMORPH:
        case IMPENETRABLE_FORMATION:
        case 0x1b65:
            if (!((SLOT(sourcePlayer, sourceSlot).flags >> 6) & 1)) {
                return 1;
            }
            break;
        }
        break;
    }
    return 0;
}
