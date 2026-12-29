#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_selection.h"

int Ov002_StartSendSelfAndChosenHandCard(Ov002Effect *effect) {
    int index;

    switch (EFFECTS.startState) {
    case 0:
        index = Ov002_FindInHand(effect->player, effect->copy);
        if (index >= 0) {
            Ov002_SendHandCardAsCost(effect->player, index);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, 2, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_SendHandCardAsCost(TURN.selectedPlayer, TURN.selectedIndex);
            return 1;
        }
        EFFECTS.startState--;
        return 0;
    }
    return 0;
}
