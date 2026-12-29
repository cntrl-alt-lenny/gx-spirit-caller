#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

/* These labels are one element before the arrays. Count is one-based here. */
extern u8 gOv002_Chain_EventsOneBased[];
extern u32 gOv002_Chain_EventDetailsOneBased[];

extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

/* Grouped events append up to 32 entries. Further events overwrite the last one. */
void Ov002_RecordEvent(int event, u32 details) {
    u16 packet[3];

    if (DUEL.linked != 0 && PLAYER_TYPE[DUEL.turnPlayer] == REMOTE_PLAYER) {
        packet[0] = event;
        packet[1] = details;
        packet[2] = details >> 16;
        Ov002_SendLinkMessage(LINK_EVENT, -1, packet, sizeof(packet));
        return;
    }
    if (EFFECTS.suppressEvents != 0) {
        return;
    }
    if (EFFECTS.eventDepth != 0) {
        u32 count = EFFECTS.eventCount + 1;
        if (count > MAX_EVENTS) {
            count = MAX_EVENTS;
        }
        EFFECTS.eventCount = count;
        gOv002_Chain_EventsOneBased[count] = event;
        /* The original reloads count after the event byte store. */
        gOv002_Chain_EventDetailsOneBased[*(volatile u32 *)&EFFECTS.eventCount] = details;
    } else {
        EFFECTS.eventCount = 1;
        EFFECTS.eventGroup++;
        EFFECTS.events[0] = event;
        EFFECTS.details[0] = details;
    }
    EFFECTS.replyPlayer = DUEL.turnPlayer;
    EFFECTS.eventReplyState = 0;
    EFFECTS.awaitingReply = 1;
    EFFECTS.hasReply = 0;
    if (event == EVENT_TO_BATTLE || event == EVENT_TO_END || event == EVENT_END_BATTLE) {
        EFFECTS.replyPlayer = 1 - DUEL.turnPlayer;
    }
}
