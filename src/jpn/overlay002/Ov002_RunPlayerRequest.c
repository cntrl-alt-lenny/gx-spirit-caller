#include "../game/ov002_turn.h"

/* The handler reads the first two request values through a different label. */
extern struct {
    char pad[0xa0];
    u16 values[8];
} gOv002_DuelRequestAndReply;
extern struct {
    char pad[0x808];
    u32 count;
} gOv002_CommandQueue;
extern char gOv002_RequestValues[], gOv002_RequestReplyValues[];
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);
extern int Ov002_RunHandDiscardOrSendRequest(int side, int count, int flags);
extern int Ov002_RunRandomHandSendRequest(int side, int opposingEffect, int count, int discard);
extern int Ov002_RunRandomHandChoiceRequest(int side, int flag, int count);
extern int Ov002_RunChooseOtherHandCardRequest(int player, int effectId, int reveal);
extern int Ov002_RunChooseHandCardRequest(int player, int effectId);
extern int Ov002_RunShowOtherDeckRequest(int player);
extern int Ov002_RunTributeChoiceRequest(int player, int excludedLocation, int count);
extern int Ov002_RunEffectTargetRequest(int player, int effectId, int argument);
extern int Ov002_RunChangeControlRequest(int recipient, int sourceSlot);
extern int Ov002_RunVanitysCallRequest(int unusedPlayer, int linkCount);
extern int Ov002_RunMonsterTypeRequest(int player, int effectId);
extern int Ov002_RunAttributeRequest(int player, int effectId, int options);
extern int Ov002_RunCardListChoiceRequest(int player, int effectId);
/* The caller passes the player even though this handler ignores it. */
extern int Ov002_CompleteRequest16(int side);
extern int Ov002_RunGraveCardChoiceRequest(int player, int effectId, int filter);
extern int Ov002_RunCardPromptRequest(int player, int effectId, int value);
extern int Ov002_RunShowSelectionRequest(int player, int effectId, int selection);
extern int Ov002_RunDamageStepRequest(int player, int setAttackUsed);
extern int Ov002_RunCoinTossRequest(void);
extern int Ov002_RunDiceRollRequest(void);
extern int Ov002_RunNumberRequest(int player, int effectId, int amount);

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
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1]);
            break;
        case 3:
            finished = Ov002_RunRandomHandSendRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1], 1);
            break;
        case 4:
            finished = Ov002_RunRandomHandSendRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1], 0);
            break;
        case 5:
            finished = Ov002_RunRandomHandChoiceRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1]);
            break;
        case 6:
            finished = Ov002_RunChooseOtherHandCardRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1]);
            break;
        case 7:
            finished = Ov002_RunChooseHandCardRequest(
                    TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0]);
            break;
        case 8:
            finished = Ov002_RunShowOtherDeckRequest(TURN.requestPlayer);
            break;
        case 9:
            finished = Ov002_RunTributeChoiceRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1]);
            break;
        case 10:
            finished = Ov002_RunEffectTargetRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1]);
            break;
        case 11:
            finished = Ov002_RunChangeControlRequest(
                    TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0]);
            break;
        case 12:
            finished =
                    Ov002_RunVanitysCallRequest(TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0]);
            break;
        case 13:
            finished =
                    Ov002_RunMonsterTypeRequest(TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0]);
            break;
        case 14:
            finished = Ov002_RunAttributeRequest(TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0],
                    gOv002_DuelRequestAndReply.values[1]);
            break;
        case 15:
            finished = Ov002_RunCardListChoiceRequest(
                    TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0]);
            break;
        case 16:
            finished = Ov002_CompleteRequest16(TURN.requestPlayer);
            break;
        case 17:
            finished = Ov002_RunGraveCardChoiceRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1]);
            break;
        case 18:
            finished = Ov002_RunCardPromptRequest(TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0],
                    gOv002_DuelRequestAndReply.values[1]);
            break;
        case 19:
            finished = Ov002_RunShowSelectionRequest(TURN.requestPlayer,
                    gOv002_DuelRequestAndReply.values[0], gOv002_DuelRequestAndReply.values[1]);
            break;
        case 20:
            finished =
                    Ov002_RunDamageStepRequest(TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0]);
            break;
        case 21:
            finished = Ov002_RunCoinTossRequest();
            break;
        case 22:
            finished = Ov002_RunDiceRollRequest();
            break;
        case 23:
            finished = Ov002_RunNumberRequest(TURN.requestPlayer, gOv002_DuelRequestAndReply.values[0],
                    gOv002_DuelRequestAndReply.values[1]);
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
