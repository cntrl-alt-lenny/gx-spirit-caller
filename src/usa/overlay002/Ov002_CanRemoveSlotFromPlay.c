#include "../game/ov002_field.h"
#include "game/card_ids.h"

extern char gOv002_Duel_SlotActive[];
extern char gOv002_Duel_SlotFlags[];
extern int Ov002_GetSlotCardId(int player, int slot);

/* No only for a face-up Miracle Jurassic Egg in a monster zone, unless bit 6 of its flags is
 * set. */
int Ov002_CanRemoveSlotFromPlay(int player, int slot, int unusedCardId) {
    int row = (player & 1) * (int)sizeof(Ov002Player);
    u16 faceUp = *(u16 *)(gOv002_Duel_SlotActive + row + slot * (int)sizeof(Ov002Slot));
    if (faceUp == 0) {
        goto yes;
    }
    if (Ov002_GetSlotCardId(player, slot) != MIRACLE_JURASSIC_EGG) {
        goto yes;
    }
    if ((*(u32 *)(gOv002_Duel_SlotFlags + row + slot * (int)sizeof(Ov002Slot)) >> 6) & 1) {
        goto yes;
    }
    if (slot <= LAST_MONSTER_SLOT) {
        return 0;
    }
yes:
    return 1;
}
