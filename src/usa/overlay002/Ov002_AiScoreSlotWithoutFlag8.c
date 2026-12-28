#include "../game/ov002_ai.h"

extern unsigned char gOv002_Duel_SlotFlags[];

int Ov002_AiScoreSlotWithoutFlag8(unsigned int player, int slotIndex) {
    unsigned char *base = gOv002_Duel_SlotFlags + (player & 1) * (int)sizeof(Ov002Player);
    unsigned int flags = *(unsigned int *)(base + slotIndex * (int)sizeof(Ov002Slot));

    if ((flags >> 8) & 1) {
        return 0;
    }
    return (slotIndex <= 4 ? 1 : 0) + 1;
}
