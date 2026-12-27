#include "game/ov002_areas.h"

/* Ov002_CanActivateWithEitherRequiredAlly: requires Ov002_CountFaceUpCardsOf(a0's bit0 flag, 0x1433)
 * or 0x1434 to succeed, then requires bit 17 of data_ov002_022cf1a8[flag]
 * (0x868-stride) to be clear, then returns whether
 * Ov002_SlotHasEffect(flag, 11, 0x12f3) reports success (0). */
typedef struct {
    char           pad0[2];
    unsigned short flag0 : 1;
    unsigned short       : 15;
} Card022033cc;

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern char data_ov002_022cf1a8[];

int Ov002_CanActivateWithEitherRequiredAlly(Card022033cc *a0)
{
    if (Ov002_CountFaceUpCardsOf(a0->flag0, 0x1433) == 0) {
        if (Ov002_CountFaceUpCardsOf(a0->flag0, 0x1434) == 0) {
            goto return_zero;
        }
    }

    if ((*(unsigned int *)(data_ov002_022cf1a8 + (a0->flag0 & 1) * 0x868) >> 17) & 1) {
        return 0;
    }

    return Ov002_SlotHasEffect(a0->flag0, PLAYER_EFFECTS, 0x12f3) == 0;

return_zero:
    return 0;
}
