/* Ov002_FitsSlotFaceUpTargetWithDifferentId: 0x868 accessor wrapper -- idx/slot-id/cf0c4 guards,
 * require Ov002_CanTargetSlot, then report whether effect->id differs from
 * Ov002_GetSlotCardId(player,idx). */
#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_FitsSlotFaceUpTargetWithDifferentId(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (((struct Ov002Slot *)(gOv002_Duel + (player & 1) * 0x868 + 0x30 + idx * 20))->id == 0)
        return 0;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (player & 1) * 0x868 + idx * 20) == 0)
        return 0;
    if (Ov002_CanTargetSlot(effect, player, idx) == 0)
        return 0;
    return effect->id != Ov002_GetSlotCardId(player, idx);
}
