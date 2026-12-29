#include "../game/ov002_ai.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

/* Tributes a monster, summons a listed monster from the hand, then may destroy a monster. A step
 * that finds nothing picked goes back to the selection. targetIndex is the place in the hand. */
int Ov002_ResolveMagicalDimension(Ov002Effect *effect) {
    unsigned int i;
    unsigned int count;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CountFittingSlots(effect) == 0) {
            return 0;
        }
        count = DUEL.players[effect->player & 1].handCount;
        for (i = 0; i < count; i++) {
            if (Ov002_ListCards(effect->player, effect->id, i) != 0) {
                return 0x7f;
            }
            count = DUEL.players[effect->player & 1].handCount;
        }
        return 0;
    case 0x7f:
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_TRIBUTE);
        Ov002_StartKind10SlotSelection(effect->player, 1, Ov002_FitsSlotMagicalDimension);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7f;
        }
        Ov002_TributeSlot(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
        return 0x7d;
    case 0x7d:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_HAND);
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7d;
        }
        EFFECTS.targetIndex = DUEL.selectedIndex;
        return 0x7b;
    case 0x7b:
        Ov002_StartSpecialSummonAskPosition(effect->player,
                &DUEL.players[effect->player & 1].hand[EFFECTS.targetIndex], 1, effect->id << 16);
        return 0x7a;
    case 0x7a:
        if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyAllMonsters) == 0) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNo(0x68);
        }
        return 0x79;
    case 0x79:
        if (DUEL.dialogResult == 0) {
            return 0;
        }
        Ov002_StartKind10SlotSelection(effect->player, effect->id,
                Ov002_FitsSlotDestroyAllMonsters);
        return 0x78;
    case 0x78:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7a;
        }
        Ov002_DestroySlot(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
        return 0;
    default:
        return 0;
    }
}
