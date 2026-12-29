#include "game/ov002_ai_cards.h"
#include "../game/ov002_list.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"

int Ov002_RunGraveCardChoiceRequest(int player, int effectId, int filter) {
    Ov002CardWord *ownerEntry;
    switch (TURN.requestState) {
    case 0:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            Ov002_AiChooseOneListCard(player, effectId, filter);
            ownerEntry = Ov002_GetChosenListCard();
            REQUEST.reply[0] = (Ov002_GetChosenListCard())->index * 2 + ownerEntry->player;
            return 1;
        }
        switch (effectId) {
        case 0x133b:
        case GILASAURUS:
        case THE_GRAVE_OF_ENKINDLING:
            Ov002_ShowPrompt(player, 0xf0);
            break;
        case THE_SHALLOW_GRAVE:
            Ov002_ShowPrompt(player, 0xef);
            break;
        default:
            return 1;
        }
        TURN.requestState++;
        return 0;
    case 1:
        Ov002_OpenCardList(player, LIST_CHOOSE_ONE, effectId, filter);
        TURN.requestState++;
        return 0;
    default:
        ownerEntry = Ov002_GetChosenListCard();
        REQUEST.reply[0] = (Ov002_GetChosenListCard())->index * 2 + ownerEntry->player;
        return 1;
    }
}
