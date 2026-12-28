#include "../game/ov002_chain.h"

extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov002_GetFittingSlots(void *effect);
extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_FitsSlotOwnAffectedMonster(Ov002Effect *effect, int player, int slot);

/* Asks for three coins. replyValues[1] is 3 or 0 if they agree: 3 requests destruction of the
 * fitting slots, 0 of the player's own affected monsters. */
int Ov002_ResolveDestroyOnThreeMatchingCoins(Ov002Effect *effect) {
    int step = EFFECTS.resolveResult;
    int mask;

    switch (step) {
    case 0x7f:
        goto handle_7f;
    case 0x80:
        break;
    default:
        goto ret0_alt;
    }
    {
        int player = effect->player;
        int slot = effect->slot;
        Ov002_RequestCoinToss(player, slot, 3, 1);
    }
    return 0x7f;

handle_7f:
    if (DUEL.replyValues[1] == 3) {
        mask = Ov002_GetFittingSlots(effect);
        Ov002_DestroySlots(effect, mask);
        goto ret0_shared;
    }
    if (DUEL.replyValues[1] == 0) {
        mask = Ov002_GetSlotMaskWhere(effect, Ov002_FitsSlotOwnAffectedMonster);
        Ov002_DestroySlots(effect, mask);
    }
ret0_shared:
    return 0;
ret0_alt:
    return 0;
}
