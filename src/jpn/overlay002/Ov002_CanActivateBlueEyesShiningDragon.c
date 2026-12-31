#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"

extern int Card_IsNegationException12D3Or147E(int card);

/* The return value of the monster test is ignored. */
int Ov002_CanActivateBlueEyesShiningDragon(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    if (!previous) {
        return 0;
    }

    if (Card_IsNegationException12D3Or147E(previous->id) != 0) {
        return 0;
    }

    Card_IsMonster(previous->id);

    for (i = 0; i < previous->targetCount; i++) {
        int target = Ov002_GetTargetSlot(previous, i);
        u16 source = (u16)((effect->player & 0xff) | ((u8)effect->slot << 8));
        if (target == source) {
            return 1;
        }
    }

    return 0;
}
