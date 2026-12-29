#include "../game/ov002_duel.h"
#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Card_IsFusion(int id);

int Ov002_FitsSlotMispolymerization(Ov002Effect *effect, int player, int idx) {
    if (idx >= 5)
        return 0;
    {
        Ov002CardWord *slot = (Ov002CardWord *)((char *)&gOv002_Duel +
                (player & 1) * 0x868 + 0x30 + idx * 20);
        unsigned int id = slot->id;
        if (id == 0)
            return 0;
        if (Card_IsFusion(id) == 0)
            return 0;
    }
    /* Keep the byte offsets for faceUp to match the indexed loads. */
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (player & 1) * 0x868 + idx * 20) == 0)
        return 0;
    return Ov002_IsSlotUnaffectedByEffect(effect, player, idx) == 0;
}
