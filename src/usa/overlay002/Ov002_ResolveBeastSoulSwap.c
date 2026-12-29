#include "../game/ov002_ai.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon.h"

extern u32 Card_GetLevel(int id);

/* Returns the target to the hand, then summons a card of the hand. targetIndex keeps the copy
 * of the returned card, targets[2] its Level for the list of cards to choose from. */
int Ov002_ResolveBeastSoulSwap(Ov002Effect *effect, Ov002Effect *context) {
    int player, slot;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov002_GetTargetSlot(effect, 0);
            player = (u8)target;
            slot = (u8)((u16)target >> 8);
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                Ov002CardWord *card = &DUEL.players[player & 1].slots[slot].card;
                EFFECTS.targetIndex = COPY_AT(card);
                Ov002_ReturnSlotToHand(effect, player, slot);
                return 0x7f;
            }
        }
        return 0;

    case 0x7f: {
        int handIndex = Ov002_FindInHand(effect->player, EFFECTS.targetIndex);

        if (handIndex < 0) {
            return 0;
        }
        effect->targets[2] = (u16)Card_GetLevel(DUEL.records[EFFECTS.targetIndex].id);
        if (Ov002_CanActivateSummonFromHandList(effect, context) != 0) {
            return 0x7d;
        }
        return 0;
    }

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
        Ov002_StartSpecialSummonAskPosition(effect->player,
                &DUEL.players[effect->player & 1].hand[DUEL.selectedIndex], 1, effect->id << 16);
        return 0;

    case 0x7e:
    default:
        return 0;
    }
}
