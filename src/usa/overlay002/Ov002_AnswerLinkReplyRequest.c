#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern char data_ov002_022cabbc[];
extern char *Card_GetName(int id);
extern int Card_IsMonster(int id);
extern int func_ov002_021ae3c0(int text, int replyMode);
extern void Ov002_SendShortLinkMessage(int message, int first, int second, int third);
extern int Ov002_HasEventReply(int player, int applyFilter);
extern int Ov002_HasChainReply(Ov002Effect *link, int player, int applyFilter);
extern void Ov002_FormatEventReplyPrompt(unsigned short *prompt);
extern void Ov002_StartLocalSelection(int kind);
extern int Ov002_AiChooseEventReply(int player, void *previous);
extern int Ov002_AiChooseChainReply(int player, Ov002Effect *link);
extern void Ov002_CopyDialogText(void *destination, unsigned int text);
extern void Ov002_AppendDialogText(void *destination, unsigned int text);
extern void Ov002_FormatText(char *destination, const char *format, const char *replacement);

int Ov002_AnswerLinkReplyRequest(void) {
    char prompt[0x100];
    Ov002Effect *card;
    int player = DUEL_INFO.localPlayer;

    card = 0;
    int promptMode;
    if (EFFECTS.replyingToChain != 0) {
        card = &LINKS[EFFECTS.current - 1];
    }
    switch (EFFECTS.linkReplyState) {
    case 0:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            if (EFFECTS.replyingToChain != 0) {
                if (Ov002_HasChainReply(card, player, 1) != 0 &&
                        Ov002_AiChooseChainReply(player, card) != 0) {
                    EFFECTS.linkReplyState = 4;
                    return 0;
                }
            } else {
                if (Ov002_HasEventReply(player, 1) != 0 &&
                        Ov002_AiChooseEventReply(player, 0) != 0) {
                    EFFECTS.linkReplyState = 4;
                    return 0;
                }
            }
            Ov002_SendShortLinkMessage(LINK_PASS_CHAIN, 0, 0, 0);
            return 1;
        }
        EFFECTS.linkReplyState++;
    case 1:
    case 5:
        if (EFFECTS.replyingToChain != 0) {
            if (Ov002_HasChainReply(card, player, 0) == 0) {
                Ov002_CopyDialogText(prompt, 0xcd);
                Ov002_AppendDialogText(prompt, (unsigned int)data_ov002_022cabbc);
                Ov002_AppendDialogText(prompt, 0xce);
                promptMode = 0;
            } else {
                if (Card_IsMonster(card->id) != 0) {
                    Ov002_FormatText(prompt, (const char *)7, Card_GetName(card->id));
                    promptMode = Ov002_HasChainReply(card, player, 1) + 1;
                } else {
                    Ov002_FormatText(prompt, (const char *)8, Card_GetName(card->id));
                    promptMode = Ov002_HasChainReply(card, player, 1) + 1;
                }
            }
        } else {
            if (Ov002_HasEventReply(player, 0) == 0) {
                Ov002_CopyDialogText(prompt, 0xcc);
                Ov002_AppendDialogText(prompt, (unsigned int)data_ov002_022cabbc);
                Ov002_AppendDialogText(prompt, 0xce);
                promptMode = 0;
            } else {
                Ov002_FormatEventReplyPrompt((unsigned short *)prompt);
                promptMode = Ov002_HasEventReply(player, 1) + 1;
            }
        }
        if (EFFECTS.linkReplyState == 5) {
            promptMode = 3;
        }
        func_ov002_021ae3c0((int)prompt, promptMode);
        EFFECTS.linkReplyState = 2;
        return 0;
    case 2:
        if (DUEL.dialogResult == 0) {
            Ov002_SendShortLinkMessage(LINK_PASS_CHAIN, 0, 0, 0);
            EFFECTS.eventCount = 0;
            return 1;
        }
        EFFECTS.linkReplyState++;
        DUEL.selectionDone = 0;
        return 0;
    case 3:
        if (EFFECTS.replyingToChain != 0) {
            Ov002_StartLocalSelection(SELECT_CHAIN_REPLY);
        } else {
            Ov002_StartLocalSelection(SELECT_EVENT_REPLY);
        }
        EFFECTS.linkReplyState++;
        return 0;
    case 4:
        if (DUEL.selectionDone == 0) {
            EFFECTS.linkReplyState = 5;
            return 0;
        }
        if (DUEL.selectedAction != ACTION_ACTIVATE) {
            DUEL.actionRunning = 1;
            EFFECTS.linkReplyState--;
            return 0;
        }
        DUEL.selectionDone = 0;
        EFFECTS.linkReplyState = 10;
        return 0;
    case 10:
        if (EFFECTS.replyingToChain != 0) {
            Ov002_SendShortLinkMessage(LINK_CHAIN_REPLY, (unsigned short)DUEL.selectedPlayer,
                    (unsigned short)DUEL.selectedArea, (unsigned short)DUEL.selectedIndex);
        } else {
            Ov002_SendShortLinkMessage(LINK_EVENT_REPLY, (unsigned short)DUEL.selectedPlayer,
                    (unsigned short)DUEL.selectedArea, (unsigned short)DUEL.selectedIndex);
        }
        return 1;
    }
    return 1;
}
