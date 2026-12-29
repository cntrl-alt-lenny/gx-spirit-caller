#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_monster.h"

/* Asks for three coins. replyValues[1] is 3 or 0 if they agree: 3 requests destruction of the
 * fitting slots, 0 of the player's own affected monsters. */
int Ov002_ResolveDestroyOnThreeMatchingCoins(Ov002Effect *effect) {
    int step = EFFECTS.resolveResult;
    int mask;

    switch (step) {
    case RESOLVE_BEGIN: {
        int player = effect->player;
        int slot = effect->slot;
        Ov002_RequestCoinToss(player, slot, 3, 1);
        return 0x7f;
    }
    case 0x7f:
        if (DUEL.replyValues[1] == 3) {
            mask = Ov002_GetFittingSlots(effect);
            Ov002_DestroySlots(effect, mask);
        } else if (DUEL.replyValues[1] == 0) {
            mask = Ov002_GetSlotMaskWhere(effect, Ov002_FitsSlotOwnAffectedMonster);
            Ov002_DestroySlots(effect, mask);
        }
        return 0;
    }
    return 0;
}
