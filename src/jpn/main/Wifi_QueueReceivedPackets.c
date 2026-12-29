#include "../game/wifi_link.h"
#include "../game/packet_queue.h"

typedef struct {
    unsigned short tag;
    unsigned short _2;
    unsigned short len;
} chunk_020341b0_t;

void Wifi_QueueReceivedPackets(int ctx, unsigned char *buf, unsigned int size) {
    unsigned int off;
    chunk_020341b0_t *c;
    unsigned short id;

    for (off = 0; off + 8 < size; off += ((c->len + 3) & ~3) + 8) {
        c = (chunk_020341b0_t *)(buf + off);
        id = c->tag & 0x7ff;
        if (id != 0) {
            PacketQueue_Add(PacketQueue_GetCurrent(), ctx, c,
                    (unsigned short)(((c->len + 3) & ~3) + 8));
        }
    }
}
