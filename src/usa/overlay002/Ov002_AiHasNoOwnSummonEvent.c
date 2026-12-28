#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai.h"

int Ov002_AiHasNoOwnSummonEvent(Ov002Effect *effect) {
    u32 i;

    for (i = 0; i < EFFECTS.eventCount; i++) {
        switch (EFFECTS.events[i]) {
        case 6:
        case 7:
        case 8:
        case 0x1f:
        case 0x20:
        case 0x21:
            if ((gOv002_Chain_EventDetails[i].player ^ gOv002_Chain_EventDetails[i].bit16) == effect->player) {
                return 0;
            }
            break;
        }
    }
    return 1;
}
