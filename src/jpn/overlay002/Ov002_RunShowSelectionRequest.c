#include "../game/ov002_turn.h"
#include "game/card_ids.h"

enum {
    DARK_DESIGNATOR = 0x1568,
    A_CAT_OF_ILL_OMEN = 0x1590,
    ARCHFIEND_S_OATH = 0x169d,
    D_D_DESIGNATOR = 0x16d3,
    MIND_CRUSH = 0x1803
};

extern char *Card_GetName(int id);
extern void Ov002_ShowOpponentSelection(int player, const char *selection);
extern int Ov002_GetEffectOptionMessage(int id, int index);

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
        case ARCHFIEND_S_OATH:
        case D_D_DESIGNATOR:
        case MIND_CRUSH:
        case FUTURE_FUSION:
            Ov002_ShowOpponentSelection(player, Card_GetName(selection));
            break;
        default:
            Ov002_ShowOpponentSelection(
                    player, (const char *)Ov002_GetEffectOptionMessage(effectId, selection));
            break;
        }
        DUEL.requestState++;
        return 0;
    } else {
        DUEL.replyValues[0] = DUEL.dialogResult;
        return 1;
    }
}
