#include "../game/ov002_events.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseCard6815(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerEndPhaseGraveEffect(turnPlayer, 0x1a9f);
}
