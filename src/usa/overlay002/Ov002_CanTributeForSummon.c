#include "../game/ov002_field.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

/* Ov002_CanTribute for a summon: some cards can never be used this way, two only in some
 * states. */
int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot) {
    switch (Ov002_GetSlotCardId(slotPlayer, slot)) {
    case 0x1422:
    case 0x14f8:
    case 0x14f9:
    case 0x154f:
    case 0x1550:
    case 0x1551:
    case OJAMA_TOKEN_1670:
    case OJAMA_TOKEN_1671:
    case OJAMA_TOKEN_1672:
        return 0;
    case 0x19ee:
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
