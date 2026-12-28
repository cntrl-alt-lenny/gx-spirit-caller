#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

/* Both targets get an effect holding half the first one's attack, in tens. It sets the first one's
 * attack to that; bit 0 of the value marks the second, which adds it instead. */
int Ov002_ResolveRiryoku(Ov002Effect *effect) {
    int second, first;
    int firstPlayer, firstSlot, secondPlayer, secondSlot, half, value;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &first) != 0) {
        if (Ov002_IsTargetStillThere(effect, 1, &second) != 0) {
            firstPlayer = first & 0xff;
            firstSlot = ((u16)first >> 8) & 0xff;
            secondPlayer = second & 0xff;
            secondSlot = ((u16)second >> 8) & 0xff;
            half = (Ov002_GetSlotAttack(firstPlayer, firstSlot) + 1) >> 1;
            if (SLOT(firstPlayer, firstSlot).faceUp == 0) {
                return 0;
            }
            if (SLOT(secondPlayer, secondSlot).faceUp == 0) {
                return 0;
            }
            value = half / 10;
            value = value * 2;
            Ov002_TryAddSlotEffect(effect, firstPlayer, firstSlot, effect->id, 2, (u16)value);
            Ov002_TryAddSlotEffect(effect, secondPlayer, secondSlot, effect->id, 2,
                    (u16)(value + 1));
        }
    }
    return 0;
}
