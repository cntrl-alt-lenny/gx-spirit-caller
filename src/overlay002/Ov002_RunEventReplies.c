#include "game/ov002_values.h"
#include "game/ov002_chain.h"
#include "game/ov002_turn.h"
#include "game/card_text.h"
#include "game/ov002_ai_event.h"
#include "game/ov002_dialog_text.h"
#include "game/ov002_duel_link.h"
#include "game/ov002_field_selection.h"
#include "game/ov002_list_actions.h"
#include "game/ov002_prompt.h"
#include "game/ov002_summon.h"

extern void Ov002_ActivateSelectedFieldCard(Ov002Effect *previous);
extern void Ov002_ActivateSelectedHandMonster(Ov002Effect *previous);

/* Lets both players reply to the recorded events, one step of EFFECTS.eventReplyState per call.
 * 0-1: ask whether to reply; 5 asks again after a cancelled choice. 2: read the answer.
 * 10-11: choose the card. 20-21: the same on the other console. 30: activate the card.
 * 50: no reply, so the other side is asked; when both have passed, the events are dropped. */
int Ov002_RunEventReplies(void) {
    char prompt[0x100];
    int step = EFFECTS.eventReplyState;
    int player;
    int promptMode;
    int event;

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
        event = EFFECTS.events[0];
        if (((unsigned int)event == RESPOND_NORMAL_SUMMON || event == RESPOND_FLIP_SUMMON ||
                (unsigned int)event == RESPOND_SPECIAL_SUMMON) &&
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
                Ov002_AppendDialogText(prompt, (unsigned int)&gOv002_DialogLineBreak);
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
        case HAND:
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
