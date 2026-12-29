#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_monster.h"

/* By the die: 1 or 2 destroys all fitting opposing monsters, 3 to 5 a chosen one, 6 all fitting
 * monsters of the player's own. */
int Ov002_ResolveDestroyByDieRoll(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        switch (DUEL.replyValues[0]) {
        case 1:
        case 2:
            Ov002_DestroySlots(effect, Ov002_GetSlotMaskWhere(effect,
                    (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters));
            break;
        case 3:
        case 4:
        case 5:
            if (Ov002_CountSlotsWhere(effect,
                        (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters)) {
                return 0x7e;
            }
            break;
        case 6:
            Ov002_DestroySlots(effect, Ov002_GetSlotMaskWhere(effect,
                    (Ov002SlotTest)Ov002_FitsSlotOwnAffectedMonster));
            break;
        }
        return 0;
    case 0x7e:
        Ov002_ShowPrompt(effect->player, MSG_DESTROY_OPPOSING_MONSTER);
        Ov002_StartSlotSelection(effect->player, effect->id,
                (int)Ov002_FitsSlotDestroyOpposingMonsters);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7e;
        }
        Ov002_DestroySlot(effect, TURN.selectedPlayer,
                TURN.selectedArea + TURN.selectedIndex);
        return 0;
    }
    return 0;
}
