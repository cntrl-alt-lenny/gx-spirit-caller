#include "../game/ov002_slot_flags.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiScoreSlotWithoutFlag8(int player, int slotIndex) {
    /* Keep the slot flags label for the indexed load from this player. */
    unsigned char *base = gOv002_Duel_SlotFlags + (player & 1) * (int)sizeof(Ov002Player);
    unsigned int flags = *(unsigned int *)(base + slotIndex * (int)sizeof(Ov002Slot));

    if ((flags >> 8) & 1) {
        return 0;
    }
    return (slotIndex <= 4 ? 1 : 0) + 1;
}
