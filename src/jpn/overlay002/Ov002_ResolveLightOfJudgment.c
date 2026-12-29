#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_selection.h"

int Ov002_ResolveLightOfJudgment(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[(1 - effect->player) & 1].handCount == 0) {
            if (Ov002_CountFittingSlots(effect) == 0) {
                return 0;
            }
        }
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        return 0x7f;
    case 0x7f:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_GetOpponentHandOrSlotAction);
        } else {
            Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
            Ov002_StartKind7LocalSelection(Ov002_GetOpponentHandOrSlotAction);
        }
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            if (DUEL.selectedArea == HAND) {
                Ov002_SendHandCardToGrave(1 - effect->player,
                        &DUEL.players[(1 - effect->player) & 1].hand[DUEL.selectedIndex], 1);
            } else {
                Ov002_SendSlotToGrave(effect, DUEL.selectedPlayer,
                        DUEL.selectedArea + DUEL.selectedIndex);
            }
            Ov002_QueueSetHandOpen(1 - effect->player, 0);
            return 0;
        }
        return 0x7f;
    default:
        return 0;
    }
}
