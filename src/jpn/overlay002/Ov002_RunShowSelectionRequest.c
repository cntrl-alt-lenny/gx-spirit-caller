#include "game/ov002_effect_cards.h"
#include "../game/ov002_turn.h"
#include "../game/card_data.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_prompt.h"

int Ov002_RunShowSelectionRequest(int player, int effectId, int selection) {
    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        return 1;
    }
    if (DUEL.requestState == 0) {
        switch (effectId) {
        case PROHIBITION:
        case DARK_DESIGNATOR:
        case A_CAT_OF_ILL_OMEN:
        case 0x1593:
        case 0x15de:
        case ARCHFIENDS_OATH:
        case D_D_DESIGNATOR:
        case MIND_CRUSH:
        case FUTURE_FUSION:
            Ov002_ShowOpponentSelection(player, (int)Card_GetName(selection));
            break;
        default:
            Ov002_ShowOpponentSelection(
                    player, Ov002_GetEffectOptionMessage(effectId, selection));
            break;
        }
        DUEL.requestState++;
        return 0;
    } else {
        DUEL.replyValues[0] = DUEL.dialogResult;
        return 1;
    }
}
