#include "../game/packet_queue.h"

void func_020322f0(PacketQueue *obj, Allocate a, Release b) {
    obj->allocate = a;
    obj->release = b;
}
