#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseCard5825(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanPlayerMonsterEffects(turnPlayer, 0x16c1);
}
