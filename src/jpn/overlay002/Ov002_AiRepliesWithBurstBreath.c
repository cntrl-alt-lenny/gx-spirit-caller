#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickPreferredTributeFromMask(int player, int forSummon, u32 mask);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

/* Try the attack of the preferred tribute as the limit in targets[0]. Use the card if the slot test then
 * accepts at least one opposing slot. */
int Ov002_AiRepliesWithBurstBreath(Ov002Effect *effect) {
    int mask;
    int tribute;                    /* player in the low byte, slot in the high byte */

    mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    tribute = Ov002_AiPickPreferredTributeFromMask(effect->player, 0, mask);
    if (tribute < 0) {
        return 0;
    }
    effect->unk7 = 1;
    effect->targets[0] = Ov002_GetSlotAttack((u8)tribute, (u8)((u16)tribute >> 8));
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 0;
}
