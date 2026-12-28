#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotBaseAttack(int player, int slot);

/* The two targets swap their base attack. */
int Ov002_ResolveAmazonessSpellcaster(Ov002Effect *effect) {
    int first, second;
    int firstPlayer, firstSlot, secondPlayer, secondSlot;
    int firstAttack, secondAttack;

    if (effect->choiceCount == 2) {
        first = Ov002_GetTargetSlot(effect, 0);
        second = Ov002_GetTargetSlot(effect, 1);
        firstPlayer = (u8)first;
        firstSlot = (u8)((u16)first >> 8);
        secondPlayer = (u8)second;
        secondSlot = (u8)((u16)second >> 8);
        if (Ov002_IsTargetStillThere(effect, 0, 0) != 0 &&
                Ov002_IsTargetStillThere(effect, 1, 0) != 0) {
            firstAttack = Ov002_GetSlotBaseAttack(firstPlayer, firstSlot);
            secondAttack = Ov002_GetSlotBaseAttack(secondPlayer, secondSlot);
            Ov002_QueueAddSlotEffect(firstPlayer, firstSlot, effect->id, 2,
                    (u16)(secondAttack > 65535 ? 65535 : secondAttack));
            Ov002_QueueAddSlotEffect(secondPlayer, secondSlot, effect->id, 2,
                    (u16)(firstAttack > 65535 ? 65535 : firstAttack));
        }
    }
    return 0;
}
