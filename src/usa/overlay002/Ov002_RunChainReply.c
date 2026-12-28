#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern unsigned int gOv002_ChainReplyLineBreak;
extern char *Card_GetName(int id);
extern int Card_IsMonster(int id);
extern int Ov002_AskForReply(int text, int replyMode);
extern void Ov002_SendShortLinkMessage(int message, int first, int second, int third);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_HasChainReply(Ov002Effect *link, int player, int applyFilter);
extern void Ov002_ActivateSelectedFieldCard(int previous);
extern void Ov002_ActivateSelectedHandMonster(int previous);
extern void Ov002_PlaceSelectedSpellOrTrap(int activate, int reply, void *previous);
extern void Ov002_StartLocalSelection(int kind);
extern int Ov002_AiChooseChainReply(int player, Ov002Effect *link);
extern void Ov002_CopyDialogText(void *destination, unsigned int text);
extern void Ov002_AppendDialogText(void *destination, unsigned int text);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

int Ov002_RunChainReply(Ov002Effect *link, int side) {
    char prompt[256];
    int promptMode;

    switch (EFFECTS.chainReplyState) {
    case 0:
        EFFECTS.chainReplyState++;
    case 1:
    case 5:
        if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
            if (Ov002_HasChainReply(link, side, 1) && Ov002_AiChooseChainReply(side, link)) {
                EFFECTS.chainReplyState = 11;
                return 0;
            }
            return 1;
        } else if (PLAYER_TYPE[side] == REMOTE_PLAYER) {
            EFFECTS.chainReplyState = 20;
        } else {
            if (Ov002_HasChainReply(link, side, 0) == 0) {
                Ov002_CopyDialogText(prompt, 0xcd);
                Ov002_AppendDialogText(prompt, (u32)&gOv002_ChainReplyLineBreak);
                Ov002_AppendDialogText(prompt, 0xce);
                promptMode = 0;
            } else if (Card_IsMonster(link->id)) {
                Ov002_FormatText(prompt, 7, Card_GetName(link->id));
                promptMode = Ov002_HasChainReply(link, side, 1) + 1;
            } else {
                Ov002_FormatText(prompt, 8, Card_GetName(link->id));
                promptMode = Ov002_HasChainReply(link, side, 1) + 1;
            }
            if (EFFECTS.chainReplyState == 5) {
                promptMode = 3;
            }
            Ov002_AskForReply((int)prompt, promptMode);
            EFFECTS.chainReplyState = 2;
        }
        return 0;
    case 2:
        if (DUEL.dialogResult == 0) {
            return 1;
        }
        EFFECTS.chainReplyState = 10;
        DUEL.selectionDone = 0;
        return 0;
    case 10:
        Ov002_StartLocalSelection(SELECT_CHAIN_REPLY);
        EFFECTS.chainReplyState++;
        return 0;
    case 11:
        if (DUEL.selectionDone == 0) {
            EFFECTS.chainReplyState = 5;
            return 0;
        }
        if (DUEL.selectedAction != ACTION_ACTIVATE) {
            DUEL.actionRunning = 1;
            EFFECTS.chainReplyState--;
            return 0;
        }
        EFFECTS.chainReplyState = 30;
        return 0;
    case 20:
        Ov002_SendShortLinkMessage(LINK_ASK_CHAIN_REPLY, (u16)EFFECTS.count, 0, 0);
        EFFECTS.hasReply = 0;
        LINK_BUFFER.replyReady = 0;
        EFFECTS.chainReplyState++;
        return 0;
    case 21:
        if (LINK_BUFFER.replyReady == 0) {
            return 0;
        }
        if (EFFECTS.hasReply == 0) {
            return 1;
        }
        EFFECTS.chainReplyState = 30;
        return 0;
    case 30:
        Ov002_QueueCommand((u16)((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SEND_CHAIN_SIDE),
                (u16)(side != (link->player ^ link->swapPlayer)), 0, 0);
        EFFECTS.chainReplyState++;
    case 31:
        switch (DUEL.selectedArea) {
        case HAND:
            if (Card_IsMonster(DUEL.selectedId)) {
                Ov002_ActivateSelectedHandMonster((int)link);
            } else {
                Ov002_PlaceSelectedSpellOrTrap(1, 1, link);
            }
            break;
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            break;
        default:
            Ov002_ActivateSelectedFieldCard((int)link);
            break;
        }
        if (DUEL.selectionDone != 0) {
            return 0;
        }
        EFFECTS.awaitingReply = 0;
        EFFECTS.hasReply = 1;
        return 1;
    default:
        return 1;
    }
}
