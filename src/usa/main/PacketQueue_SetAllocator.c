#include "../game/packet_queue.h"

void PacketQueue_SetAllocator(PacketQueue *obj, Allocate a, Release b) {
    obj->allocate = a;
    obj->release = b;
}
