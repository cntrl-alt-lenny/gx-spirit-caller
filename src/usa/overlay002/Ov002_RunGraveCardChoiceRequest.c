#include "../game/ov002_list.h"
#include "game/card_ids.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply

enum { THE_SHALLOW_GRAVE = 0x1365 };

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);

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
