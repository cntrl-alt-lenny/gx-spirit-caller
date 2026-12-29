#include "../game/wifi_link.h"
#include "../game/packet_queue.h"

typedef struct {
    unsigned short tag;
    unsigned short unk02;
    unsigned short length;
} WifiReceivedChunk;

void Wifi_QueueReceivedPackets(int ctx, unsigned char *buf, unsigned int size) {
    unsigned int off;
    WifiReceivedChunk *c;
    unsigned short id;

    for (off = 0; off + 8 < size; off += ((c->length + 3) & ~3) + 8) {
        c = (WifiReceivedChunk *)(buf + off);
        id = c->tag & 0x7ff;
        if (id != 0) {
            PacketQueue_Add(PacketQueue_GetCurrent(), ctx, c,
                    (unsigned short)(((c->length + 3) & ~3) + 8));
        }
    }
}
