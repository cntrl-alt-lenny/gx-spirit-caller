#include "../game/ov002_ai.h"

extern int Card_GetFlipKind(int id);

extern char data_ov002_022cf0c4[];

int func_ov002_0228d944(int player, int slotIndex) {
    int result = 0;
    int slotOffset = slotIndex * (int)sizeof(Ov002Slot);
    int playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    int row = (int)&DUEL + playerOffset;
    Ov002Slot *slot = (Ov002Slot *)(row + slotOffset + 0x30);

    if (Card_GetFlipKind(slot->card.id) != 0) {
        int faceUpRow = (int)data_ov002_022cf0c4 + playerOffset;
        if (*(unsigned short *)(slotOffset + faceUpRow) != 0) {
            result = 1;
        }
    }
    return result;
}
