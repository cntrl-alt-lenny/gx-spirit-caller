#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov002_SendLinkEvents(int askForReply) {
    u16 packet[2 + 3 * MAX_EVENTS];
    u32 i, words;
    u8 *event;
    u32 count;

    if (TURN.linked == 0) {
        return;
    }
    /* Keep the events offset in the load as the byte cursor advances. */
    event = (u8 *)&EFFECTS;
    i = 0;
    count = EFFECTS.eventCount;
    words = 0;
    packet[words++] = count;
    for (; i < count; i++) {
        u32 value;
        packet[words++] = event[0x5dc];
        value = EFFECTS.details[i];
        packet[words++] = value;
        packet[words++] = value >> 16;
        event++;
    }
    Ov002_SendLinkMessage(
            (u16)(askForReply ? LINK_ASK_EVENT_REPLY : LINK_EVENTS), -1, packet, words * 2);
}
