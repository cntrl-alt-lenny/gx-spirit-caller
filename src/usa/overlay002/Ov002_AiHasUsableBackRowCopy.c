#include "../game/ov002_ai.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov002Effect *other);

int Ov002_AiHasUsableBackRowCopy(int player, int targetId) {
    int i;
    char *row = (char *)&DUEL + (player & 1) * (int)sizeof(Ov002Player);
    char *cardCursor = row + 0x94;

    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
        if (((Ov002CardWord *)cardCursor)->id != 0) {
            if (Ov002_GetSlotCardId(player, i) == targetId) {
                if (Ov002_CanActivateSlotAgainstEffect(player, player, i, 0) != 0) {
                    return 1;
                }
            }
        }
        cardCursor += sizeof(Ov002Slot);
    }
    return 0;
}
