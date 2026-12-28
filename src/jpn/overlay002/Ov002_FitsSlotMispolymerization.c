/* Ov002_FitsSlotMispolymerization: 0x868 accessor wrapper -- idx/slot-id guards, query
 * Card_IsFusion(id), then cf0c4 guard, then report whether
 * Ov002_IsSlotUnaffectedByEffect(effect,player,idx) is clear. */
#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Card_IsFusion(int id);

int Ov002_FitsSlotMispolymerization(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5)
        return 0;
    {
        struct Ov002Slot *slot = (struct Ov002Slot *)(gOv002_Duel + (player & 1) * 0x868 + 0x30 + idx * 20);
        unsigned int id = slot->id;
        if (id == 0)
            return 0;
        if (Card_IsFusion(id) == 0)
            return 0;
    }
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (player & 1) * 0x868 + idx * 20) == 0)
        return 0;
    return Ov002_IsSlotUnaffectedByEffect(effect, player, idx) == 0;
}
