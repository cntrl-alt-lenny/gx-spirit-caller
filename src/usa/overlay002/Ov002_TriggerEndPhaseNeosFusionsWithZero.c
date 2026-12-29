#include "../game/ov002_events.h"

int Ov002_TriggerEndPhaseNeosFusionsWithZero(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerEndPhaseNeosFusions(turnPlayer, 0x0);
}
