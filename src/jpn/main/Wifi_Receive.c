#include "../game/packet_queue.h"
#include "../game/wifi_session.h"

/* Copies the pieces at the head of the queue to `out`, up to the last one of a message, and returns
 * the message's length. Returns 0 when the queue is empty or the next piece is of another channel;
 * part of the message may be in `out` then. */
int Wifi_Receive(int channel, char *out) {
    unsigned int length;

    for (;;) {
        LinkPacket *packet = PacketQueue_Peek(PacketQueue_GetCurrent(), &length);

        if (packet != 0) {
            unsigned short id = packet->id & LINK_CHANNEL_MASK;
            if (id != channel) {
                return 0;
            }

            MI_CpuCopyBytes(packet + 1, out + packet->pos, packet->size);

            if (packet->flags & LINK_PACKET_LAST) {
                PacketQueue_Drop(PacketQueue_GetCurrent());
                return packet->pos + packet->size;
            }

            PacketQueue_Drop(PacketQueue_GetCurrent());
        } else {
            return 0;
        }
    }
}
