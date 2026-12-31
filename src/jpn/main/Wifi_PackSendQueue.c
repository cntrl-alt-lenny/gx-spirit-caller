#include "../game/wifi_link.h"
#include <nitro/mi.h>

#include "../game/wifi_session.h"

unsigned int Wifi_PackSendQueue(LinkSendList *list, unsigned char *dst, unsigned int capacity) {
    unsigned int used;
    int aligned;
    LinkMessage *message;
    if (list == 0) {
        return 0;
    }
    used = 0;
    SendQueue_FinishPackedMessages(list);
    for (message = list->oldest; message != 0; message = message->newer) {
        if (message->sent < message->size) {
            int remaining;
            int size;
            if (used >= capacity) {
                break;
            }
            size = capacity - used - sizeof(LinkPacket);
            if (size <= 0) {
                break;
            }
            remaining = message->size - message->sent;
            if (remaining < size) {
                size = remaining;
            }
            aligned = (size + 3) & ~3;
            if (aligned > 0) {
                LinkPacket *packet = (LinkPacket *)(dst + used);
                packet->id = message->channel | (message->sender << LINK_SENDER_SHIFT);
                packet->pos = message->sent;
                used += sizeof(LinkPacket);
                packet->size = size;
                packet->flags = 0;
                if (message->sent == 0) {
                    packet->flags |= LINK_PACKET_FIRST;
                }
                if (message->sent + size >= message->size) {
                    packet->flags |= LINK_PACKET_LAST;
                }
                MI_CpuCopyBytes((unsigned char *)message->data + message->sent, dst + used, size);
                used += size;
                if (size < aligned) {
                    int padding = aligned - size;
                    MI_CpuFill8(dst + used, 0, padding);
                    used += padding;
                }
            }
            message->sent += size;
            if (message->sent < message->size) {
                break;
            }
        }
    }
    return used;
}
