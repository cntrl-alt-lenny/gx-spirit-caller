#include "../game/ov002_duel.h"
#include "ov002_core.h"
#include "../game/ov002_effect.h"

int Ov002_FitsSlotFaceUpTargetWithDifferentId(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (((Ov002CardWord *)((char *)&gOv002_Duel + (player & 1) * 0x868 + 0x30 + idx * 20))->id == 0)
        return 0;
    /* Keep the byte offsets for faceUp to match the indexed loads. */
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (player & 1) * 0x868 + idx * 20) == 0)
        return 0;
    if (Ov002_CanTargetSlot(effect, player, idx) == 0)
        return 0;
    return effect->id != Ov002_GetSlotCardId(player, idx);
}
