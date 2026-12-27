#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTrapMonster(int player, int);

int Ov002_FitsSlotDestroyOpposingSpellTraps(Ov002Effect *effect, int player, int targetSlot) {
    if (player == effect->player) {
        return 0;
    }
    if (targetSlot < 5) {
        if (Ov002_IsTrapMonster(player, targetSlot) == 0) {
            return 0;
        }
    }
    char *rowptr = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player);
    Ov002CardWord *slot = (Ov002CardWord *)(rowptr + targetSlot * (int)sizeof(Ov002Slot) + 0x30);

    if (slot->id == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(effect, player, targetSlot, 0) != 0;
}
