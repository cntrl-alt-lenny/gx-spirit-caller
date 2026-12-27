#include "../game/ov002_turn.h"

extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);
extern int Ov002_SendDuelLinkData(void *packet, int byteCount);
extern void Ov002_AdjustLinkMessageBalance(int message, int sending);

/* A header of -1 omits the second halfword. Payload lengths are in bytes. */
void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes) {
    unsigned short packet[128];
    int words = 0;

    packet[words++] = message;
    if (header != -1) {
        packet[words++] = header;
    }
    if (bytes > 0) {
        Ov002_CopyDuelBytes(&packet[words], payload, bytes);
        words += (unsigned)(bytes + 1) >> 1;
    }
    Ov002_AdjustLinkMessageBalance(message, 1);
    Ov002_SendDuelLinkData(packet, words * 2);
}
