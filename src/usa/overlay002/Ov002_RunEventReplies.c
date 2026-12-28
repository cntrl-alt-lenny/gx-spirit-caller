#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern char gOv002_DialogLineBreak[];
extern int Card_IsMonster(int id);
extern int Ov002_AskForReply(int text, int replyMode);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int Ov002_DecideDuelWinner(void);
extern void Ov002_SendLinkEvents(int askForReply);
extern int Ov002_HasEventReply(int player, int applyFilter);
extern void Ov002_FormatEventReplyPrompt(char *prompt);
extern void Ov002_ActivateSelectedFieldCard(int previous);
extern void Ov002_ActivateSelectedHandMonster(int previous);
extern void Ov002_PlaceSelectedSpellOrTrap(int activate, int reply, void *previous);
extern void Ov002_ChooseAreaAction(int unused, int player, int area);
extern void Ov002_StartLocalSelection(int kind);
extern int Ov002_AiChooseEventReply(int player, Ov002Effect *previous);
extern void Ov002_CopyDialogText(char *destination, unsigned int text);
extern void Ov002_AppendDialogText(char *destination, unsigned int text);

int Ov002_RunEventReplies(void) {
    char prompt[0x100];
    int step = EFFECTS.eventReplyState;
    int player;
    int promptMode;
    int kind;

    player = EFFECTS.replyPlayer;
    switch (step) {
    case 0:
        if (Ov002_DecideDuelWinner() != 0) {
            EFFECTS.awaitingReply = 0;
            return 1;
        }
        EFFECTS.hasReply = 0;
        EFFECTS.eventReplyState++;
    case 1:
    case 5:
        kind = EFFECTS.events[0];
        if (((unsigned int)kind == 0x1f || kind == 0x20 || (unsigned int)kind == 0x21) &&
                Ov002_HasEventReply(player, 0) == 0) {
            EFFECTS.eventReplyState = 50;
            return 1;
        }
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            if (Ov002_HasEventReply(player, 1) != 0 &&
                    Ov002_AiChooseEventReply(player, 0) != 0) {
                EFFECTS.eventReplyState = 11;
            } else {
                EFFECTS.eventReplyState = 50;
            }
        } else if (PLAYER_TYPE[player] == REMOTE_PLAYER) {
            EFFECTS.eventReplyState = 20;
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
            if (EFFECTS.eventReplyState == 5) {
                promptMode = 3;
            }
            Ov002_AskForReply((int)prompt, promptMode);
            EFFECTS.eventReplyState = 2;
        }
        return 1;
    case 2:
        if (DUEL.dialogResult == 0) {
            EFFECTS.eventReplyState = 50;
            return 1;
        }
        EFFECTS.eventReplyState = 10;
        DUEL.selectionDone = 0;
        return 1;
    case 10:
        Ov002_StartLocalSelection(SELECT_EVENT_REPLY);
        EFFECTS.eventReplyState++;
        return 1;
    case 11:
        if (DUEL.selectionDone == 0) {
            EFFECTS.eventReplyState = 5;
            return 1;
        }
        switch (DUEL.selectedAction) {
        case ACTION_ACTIVATE:
            EFFECTS.eventReplyState = 30;
            return 1;
        case 1:
            Ov002_OpenCardList(
                    DUEL.selectedPlayer, DUEL.selectedArea - HAND, -1, DUEL.selectedArea);
            EFFECTS.eventReplyState--;
            return 1;
        default:
            EFFECTS.eventReplyState = step - 1;
            return 1;
        }
    case 20:
        Ov002_SendLinkEvents(1);
        EFFECTS.hasReply = 0;
        LINK_BUFFER.replyReady = 0;
        EFFECTS.eventReplyState++;
        return 1;
    case 21:
        if (!LINK_BUFFER.replyReady) {
            return 1;
        }
        if (EFFECTS.hasReply == 0) {
            EFFECTS.eventReplyState = 50;
            return 1;
        }
        EFFECTS.eventReplyState = 30;
        return 1;
    case 30:
        switch (DUEL.selectedArea) {
        case 11:
            if (Card_IsMonster(DUEL.selectedId) != 0) {
                Ov002_ActivateSelectedHandMonster(0);
            } else {
                Ov002_PlaceSelectedSpellOrTrap(1, 0, 0);
            }
            break;
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            Ov002_ChooseAreaAction(0, DUEL.selectedPlayer, DUEL.selectedArea);
            break;
        default:
            Ov002_ActivateSelectedFieldCard(0);
            break;
        }
        if (DUEL.selectionDone != 0) {
            return 1;
        }
        EFFECTS.hasReply = 1;
        EFFECTS.awaitingReply = 0;
        return 1;
    case 50:
        EFFECTS.replyPlayer = 1 - player;
        if (EFFECTS.replyPlayer != DUEL.turnPlayer) {
            EFFECTS.eventReplyState = 0;
            return 1;
        }
        EFFECTS.eventCount = 0;
        EFFECTS.awaitingReply = 0;
        return 1;
    }
    return 1;
}
