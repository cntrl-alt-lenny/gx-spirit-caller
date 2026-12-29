#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartChooseAndSendHandCard(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0: {
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, 2, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        EFFECTS.startState++;
        return 0;
    }
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_SendHandCardAsCost(TURN.selectedPlayer, TURN.selectedIndex);
            return 1;
        }
        EFFECTS.startState--;
        return 0;
    default:
        return 0;
    }
}
