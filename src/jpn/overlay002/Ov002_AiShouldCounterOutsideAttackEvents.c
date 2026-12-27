#include "../game/ov002_ai.h"

extern int Ov002_AiShouldCounterOpposingThreat(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiShouldCounterOutsideAttackEvents(Ov002Effect *effect, Ov002Effect *previous) {
    int eventCount = EFFECTS.eventCount;

    if (eventCount == 0) {
        return 0;
    }
    {
        u8 event = EFFECTS.events[0];
        if (event <= 5) {
            return 0;
        }
        switch (event) {
        case 0x12:
        case 0x13:
            return 0;
        }
    }
    return Ov002_AiShouldCounterOpposingThreat(effect, previous);
}
