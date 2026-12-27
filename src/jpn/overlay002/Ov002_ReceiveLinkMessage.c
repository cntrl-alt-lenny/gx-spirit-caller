#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_selection.h"

extern struct {
    u16 first;
    u16 second;
    u16 third;
    u16 rest[381];
} data_ov002_022cd88a;
extern u16 data_ov002_022cd88c[];
extern char data_ov002_022d0e3c[];
extern int Card_IsMonster(int id);
extern int func_ov002_021ae674(void);
extern void *Ov002_HasLinkEnded(void);
extern void Ov002_SendShortLinkMessage(int message, int first, int second, int third);
extern void Ov002_AdjustLinkMessageBalance(int message, int sending);
extern void Ov002_RecordSpellTrapActivation(Ov002Effect *link, int index);
extern void Ov002_ReceiveCommand(u16 command, u16, u16, u16);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2ae4(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_021e2d90(int mode, u32 packed, int copy, u32 value);
extern int func_ov002_021fd838(Ov002Effect *card);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern void Ov002_StartPlayerRequestWithValues(int player, int kind, void *values, int count);
extern void Ov002_BeginLinkedSummonPlacement(void);
extern int Ov002_ReceiveDuelLinkData(void *buffer);
extern int Ov002_IsDuelLinkConnected(void);
extern void Ov002_CopyDuelBytes(int destination, int source, int size);
#define COPY_BYTES(d, s, n) Ov002_CopyDuelBytes((int)(d), (int)(s), n)

int Ov002_ReceiveLinkMessage(void) {
    u32 size;
    int i;
    u16 *eventData;
    int eventCount;
    Ov002Effect *effect;

    if (LINK_BUFFER.resultReady) {
        return 1;
    }
    LINK_BUFFER.message = 0;
    size = Ov002_ReceiveDuelLinkData(&LINK_BUFFER);
    if (size == 0) {
        if (!Ov002_IsDuelLinkConnected() || Ov002_HasLinkEnded()) {
            DUEL.linkEnded = 1;
            return 0;
        }
        return 1;
    }
    Ov002_AdjustLinkMessageBalance(LINK_BUFFER.message, 0);
    switch (LINK_BUFFER.message) {
    case 0:
        return 1;
    case LINK_RESULT:
        LINK_BUFFER.resultReady = 1;
        Ov002_SendShortLinkMessage(LINK_RESULT_ACK, 0, 0, 0);
        func_ov002_021ae674();
        return 1;
    case LINK_RESULT_ACK:
        LINK_BUFFER.resultReady = 1;
        return 1;
    case LINK_BEGIN_PLACEMENT:
        COPY_BYTES(&data_ov002_022cd220, &data_ov002_022cd88a, sizeof(Ov002Selection));
        Ov002_BeginLinkedSummonPlacement();
        return 1;
    case LINK_SELECTION:
        COPY_BYTES(&data_ov002_022cd220, &data_ov002_022cd88a, sizeof(Ov002Selection));
        return 1;
    case LINK_PLACEMENT_ACK:
        LINK_BUFFER.flags |= LINK_PLACEMENT_DONE;
        return 1;
    case LINK_EVENT:
        Ov002_RecordEvent(LINK_BUFFER.args[0], LINK_BUFFER.args[1] | (LINK_BUFFER.args[2] << 16));
        return 1;
    case LINK_EVENT_GROUP:
        switch (LINK_BUFFER.args[0]) {
        case 1:
            func_ov002_021e2a4c();
            break;
        case 2:
            func_ov002_021e2ae4();
            break;
        case 0:
            func_ov002_021e2b6c();
            break;
        }
        return 1;
    case LINK_ASK_EVENT_REPLY:
        EFFECTS.current = 0;
        EFFECTS.linkReplyState = 0;
        EFFECTS.replyingToChain = 0;
        LINK_BUFFER.flags |= LINK_REPLY_REQUESTED;
    case LINK_EVENTS:
        eventCount = LINK_BUFFER.args[0];
        EFFECTS.eventCount = eventCount;
        eventData = (u16 *)&data_ov002_022cd88a;
        ++eventData;
        for (i = 0; i < eventCount; i++) {
            EFFECTS.events[i] = eventData[0];
            EFFECTS.details[i] = eventData[1] | (eventData[2] << 16);
            eventData += 3;
        }
        return 1;
    case LINK_PASS_EVENT:
        LINK_BUFFER.flags |= LINK_REPLY_READY;
        return 1;
    case LINK_EVENT_REPLY:
        DUEL.selectionPlayer = DUEL_INFO.localPlayer ^ 1;
        Ov002_RecordSelectedAction(data_ov002_022cd88a.first, data_ov002_022cd88a.second,
                data_ov002_022cd88a.third, 3);
        EFFECTS.hasReply = 1;
        LINK_BUFFER.flags |= LINK_REPLY_READY;
        return 1;
    case LINK_CHAIN_ENTRY:
        COPY_BYTES(&LINKS[LINK_BUFFER.args[0]], data_ov002_022cd88c, sizeof(Ov002Effect));
        return 1;
    case LINK_CURRENT_INDEX:
        EFFECTS.current = LINK_BUFFER.args[0];
        return 1;
    case LINK_QUEUE_EFFECT:
        func_ov002_021e2d90(LINK_BUFFER.args[0], LINK_BUFFER.args[1] | (LINK_BUFFER.args[2] << 16),
                LINK_BUFFER.args[5], LINK_BUFFER.args[3] | (LINK_BUFFER.args[4] << 16));
        return 1;
    case LINK_ASK_CHAIN_REPLY:
        EFFECTS.current = LINK_BUFFER.args[0];
        EFFECTS.linkReplyState = 0;
        EFFECTS.replyingToChain = 1;
        LINK_BUFFER.flags |= LINK_REPLY_REQUESTED;
        return 1;
    case LINK_PASS_CHAIN:
        LINK_BUFFER.flags |= LINK_REPLY_READY;
        return 1;
    case LINK_CHAIN_REPLY:
        DUEL.selectionPlayer = DUEL_INFO.localPlayer ^ 1;
        Ov002_RecordSelectedAction(data_ov002_022cd88a.first, data_ov002_022cd88a.second,
                data_ov002_022cd88a.third, 3);
        EFFECTS.hasReply = 1;
        LINK_BUFFER.flags |= LINK_REPLY_READY;
        return 1;
    case LINK_REQUEST:
        Ov002_StartPlayerRequestWithValues(
                DUEL_INFO.localPlayer, LINK_BUFFER.args[0], data_ov002_022cd88c, 8);
        DUEL.requestRemote = 1;
        return 1;
    case LINK_ANSWER:
        COPY_BYTES(data_ov002_022d0e3c, &data_ov002_022cd88a, 16);
        LINK_BUFFER.flags |= LINK_ANSWER_READY;
        return 1;
    case LINK_START:
        i = LINK_BUFFER.args[0];
        EFFECTS.current = i;
        COPY_BYTES(&LINKS[i], data_ov002_022cd88c, sizeof(Ov002Effect));
        data_ov002_022cdb88.first.start = 0;
        LINK_BUFFER.flags |= LINK_START_REQUESTED;
        return 1;
    case LINK_STARTED:
        LINK_BUFFER.flags |= LINK_START_DONE;
        COPY_BYTES(&LINKS[EFFECTS.current], &data_ov002_022cd88a, sizeof(Ov002Effect));
        return 1;
    case LINK_CHOOSE:
        i = LINK_BUFFER.args[0];
        EFFECTS.current = i;
        COPY_BYTES(&LINKS[i], data_ov002_022cd88c, sizeof(Ov002Effect));
        data_ov002_022cdb88.second.choose = 0;
        LINK_BUFFER.flags |= LINK_CHOICE_REQUESTED;
        return 1;
    case LINK_CHOSEN:
        LINK_BUFFER.flags |= LINK_CHOICE_DONE;
        COPY_BYTES(&LINKS[EFFECTS.current], &data_ov002_022cd88a, sizeof(Ov002Effect));
        return 1;
    case LINK_RESOLVE:
        i = LINK_BUFFER.args[0];
        effect = &LINKS[i];
        EFFECTS.current = i;
        COPY_BYTES(effect, data_ov002_022cd88c, sizeof(Ov002Effect));
        if (!effect->activationNegated) {
            if (!Card_IsMonster(effect->id) &&
                    DUEL_INFO.localPlayer == (effect->player ^ effect->swapPlayer)) {
                *(u16 *)&DUEL.records[effect->copy] |= 0x8000;
            }
            Ov002_RecordSpellTrapActivation(effect, EFFECTS.current);
        }
        if (!func_ov002_021fd838(effect)) {
            Ov002_SendShortLinkMessage(LINK_RESOLVED, 0, 0, 0);
            return 1;
        }
        data_ov002_022cdb88.second.resolve = 0;
        LINK_BUFFER.flags |= LINK_RESOLUTION_REQUESTED;
        return 1;
    case LINK_RESOLVED:
        EFFECTS.resolveResult = 0;
        if (size < sizeof(Ov002Effect)) {
            return 1;
        }
        if (EFFECTS.count > 1) {
            COPY_BYTES(&LINKS[EFFECTS.count - 2], &data_ov002_022cd88a, 2 * sizeof(Ov002Effect));
        } else {
            COPY_BYTES(&LINKS[EFFECTS.count - 1], &data_ov002_022cd88a, sizeof(Ov002Effect));
        }
        return 1;
    case 6:
        return 1;
    case LINK_COMMAND:
        Ov002_ReceiveCommand(
                LINK_BUFFER.args[0], LINK_BUFFER.args[1], LINK_BUFFER.args[2], LINK_BUFFER.args[3]);
        return 1;
    case LINK_COMMAND_ACK:
        LINK_BUFFER.flags |= LINK_COMMAND_DONE;
        return 1;
    case LINK_END:
        DUEL.linkEnded = 1;
        return 0;
    default:
        Ov002_SendShortLinkMessage(LINK_END, 0, 0, 0);
        DUEL.linkEnded = 1;
        return 0;
    }
}
