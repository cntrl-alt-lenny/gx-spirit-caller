#include "../game/ov002_chain_state.h"
#include "../game/ov002_events.h"

typedef unsigned short u16;
typedef unsigned int u32;
int Ov002_IsTriggerEventMissing(Ov002Effect *self) {
    u32 i;
    Ov002Chain *cursor;
    u32 kind = self->event;
    u32 value;
    u32 count;
    switch (kind) {
    case 6:
    case 7:
    case 8:
    case 11:
    case 12:
    case 22:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        value = self->value & 0x1ff;
        break;
    default:
        return 0;
    }
    cursor = &gOv002_Chain;
    count = cursor->eventCount;
    for (i = 0; i < count; i++, cursor = (Ov002Chain *)((char *)cursor + 1)) {
        if (kind == cursor->events[0]) {
            switch (cursor->events[0]) {
            case 6:
            case 7:
            case 8:
            case 11:
            case 12:
            case 22:
            case 25:
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
                if (value == (gOv002_Chain.details[i] & 0x1ff)) {
                    return 0;
                }
                break;
            }
        }
    }
    return 1;
}
