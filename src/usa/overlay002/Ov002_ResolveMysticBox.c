#include "../game/ov002_effect_steps.h"

extern int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern void Ov002_RequestChangeControl(int player, int slot);

/* Destroys the first target, then gives the second to the other player. */
int Ov002_ResolveMysticBox(Ov002Effect *effect) {
    int first, second;
    int player0, slot0, player1, slot1;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount == 2) {
        first = Ov002_GetTargetSlot(effect, 0);
        second = Ov002_GetTargetSlot(effect, 1);
        player0 = (u8)first;
        slot0 = (u8)((u16)first >> 8);
        player1 = (u8)second;
        slot1 = (u8)((u16)second >> 8);
        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN:
            if (Ov002_IsTargetStillThere(effect, 0, 0) && Ov002_IsTargetStillThere(effect, 1, 0) &&
                    player0 != effect->player && player1 == effect->player) {
                Ov002_TryDestroySlot(effect, player0, slot0);
                return 0x7f;
            }
            return 0;
        case 0x7f:
            Ov002_TryAddSlotEffect(effect, player1, slot1, effect->id, 5, player0);
            if (Ov002_IsSlotUnaffectedByEffect(effect, player1, slot1) == 0) {
                Ov002_RequestChangeControl(player1, slot1);
            }
            return 0;
        }
    }
    return 0;
}
