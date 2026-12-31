#include "../game/wifi_link.h"
#include "../game/packet_queue.h"

void Wifi_QueueReceivedPackets(int ctx, unsigned char *buf, unsigned int size) {
    unsigned int off;
    LinkPacket *c;
    unsigned short channel;

    for (off = 0; off + 8 < size; off += ((c->size + 3) & ~3) + 8) {
        c = (LinkPacket *)(buf + off);
        channel = c->id & LINK_CHANNEL_MASK;
        if (channel != 0) {
            PacketQueue_Add(PacketQueue_GetCurrent(), ctx, c,
                    (unsigned short)(((c->size + 3) & ~3) + 8));
        }
    }
}
