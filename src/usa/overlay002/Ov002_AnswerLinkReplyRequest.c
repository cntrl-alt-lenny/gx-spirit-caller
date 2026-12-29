#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_duel_link.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_prompt.h"

extern char gOv002_DialogLineBreak[];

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
                Ov002_AppendDialogText(prompt, (unsigned int)gOv002_DialogLineBreak);
                Ov002_AppendDialogText(prompt, 0xce);
                promptMode = 0;
            } else {
                if (Card_IsMonster(card->id) != 0) {
                    Ov002_FormatText(prompt, 7, Card_GetName(card->id));
                    promptMode = Ov002_HasChainReply(card, player, 1) + 1;
                } else {
                    Ov002_FormatText(prompt, 8, Card_GetName(card->id));
                    promptMode = Ov002_HasChainReply(card, player, 1) + 1;
                }
            }
        } else {
            if (Ov002_HasEventReply(player, 0) == 0) {
                Ov002_CopyDialogText(prompt, 0xcc);
                Ov002_AppendDialogText(prompt, (unsigned int)gOv002_DialogLineBreak);
                Ov002_AppendDialogText(prompt, 0xce);
                promptMode = 0;
            } else {
                Ov002_FormatEventReplyPrompt(prompt);
                promptMode = Ov002_HasEventReply(player, 1) + 1;
            }
        }
        if (EFFECTS.linkReplyState == 5) {
            promptMode = 3;
        }
        Ov002_AskForReply((int)prompt, promptMode);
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
