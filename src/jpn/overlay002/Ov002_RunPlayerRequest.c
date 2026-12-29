#include "../game/ov002_turn.h"
#include "../game/ov002_duel_link.h"
#include "../game/ov002_request.h"

extern struct {
    char pad[0x808];
    u32 count;
} gOv002_CommandQueue;
extern char gOv002_RequestValues[], gOv002_RequestReplyValues[];
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);

int Ov002_RunPlayerRequest(void) {
    struct {
        u16 kind;
        char payload[16];
    } message;
    int finished;
    if (TURN.requestActive == 0) {
        return 0;
    }
    if (TURN.requestRemote != 0 && TURN.requestPlayer == (DUEL_INFO.localPlayer ^ 1)) {
        /* Send once, then poll the answer bit until the peer replies. */
        if (TURN.requestRemote == 2) {
            message.kind = TURN.requestKind;
            Ov002_CopyDuelBytes(message.payload, gOv002_RequestValues, sizeof(message.payload));
            Ov002_SendLinkMessage(LINK_REQUEST, -1, &message, sizeof(message));
            TURN.requestRemote = 1;
        }
        finished = LINK_BUFFER.answerReady;
    } else {
        switch (TURN.requestKind) {
        case 1:
        case 2:
            finished = Ov002_RunHandDiscardOrSendRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1]);
            break;
        case 3:
            finished = Ov002_RunRandomHandSendRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1], 1);
            break;
        case 4:
            finished = Ov002_RunRandomHandSendRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1], 0);
            break;
        case 5:
            finished = Ov002_RunRandomHandChoiceRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1]);
            break;
        case 6:
            finished = Ov002_RunChooseOtherHandCardRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1]);
            break;
        case 7:
            finished = Ov002_RunChooseHandCardRequest(
                    TURN.requestPlayer, REQUEST.values[0]);
            break;
        case 8:
            finished = Ov002_RunShowOtherDeckRequest(TURN.requestPlayer);
            break;
        case 9:
            finished = Ov002_RunTributeChoiceRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1]);
            break;
        case 10:
            finished = Ov002_RunEffectTargetRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1]);
            break;
        case 11:
            finished = Ov002_RunChangeControlRequest(
                    TURN.requestPlayer, REQUEST.values[0]);
            break;
        case 12:
            finished =
                    Ov002_RunVanitysCallRequest(TURN.requestPlayer, REQUEST.values[0]);
            break;
        case 13:
            finished =
                    Ov002_RunMonsterTypeRequest(TURN.requestPlayer, REQUEST.values[0]);
            break;
        case 14:
            finished = Ov002_RunAttributeRequest(TURN.requestPlayer, REQUEST.values[0],
                    REQUEST.values[1]);
            break;
        case 15:
            finished = Ov002_RunCardListChoiceRequest(
                    TURN.requestPlayer, REQUEST.values[0]);
            break;
        case 16:
            finished = Ov002_CompleteRequest16(TURN.requestPlayer);
            break;
        case 17:
            finished = Ov002_RunGraveCardChoiceRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1]);
            break;
        case 18:
            finished = Ov002_RunCardPromptRequest(TURN.requestPlayer, REQUEST.values[0],
                    REQUEST.values[1]);
            break;
        case 19:
            finished = Ov002_RunShowSelectionRequest(TURN.requestPlayer,
                    REQUEST.values[0], REQUEST.values[1]);
            break;
        case 20:
            finished =
                    Ov002_RunDamageStepRequest(TURN.requestPlayer, REQUEST.values[0]);
            break;
        case 21:
            finished = Ov002_RunCoinTossRequest();
            break;
        case 22:
            finished = Ov002_RunDiceRollRequest();
            break;
        case 23:
            finished = Ov002_RunNumberRequest(TURN.requestPlayer, REQUEST.values[0],
                    REQUEST.values[1]);
            break;
        default:
            return 1;
        }
    }
    if (finished != 0) {
        if (gOv002_CommandQueue.count != 0) {
            return 1;
        }
        if (TURN.requestRemote != 0 && TURN.requestPlayer == DUEL_INFO.localPlayer) {
            Ov002_SendLinkMessage(LINK_ANSWER, -1, gOv002_RequestReplyValues, sizeof(TURN.replyValues));
        }
        TURN.requestActive = 0;
    }
    return 1;
}
