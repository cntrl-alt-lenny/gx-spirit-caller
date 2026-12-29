#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseCard5255(int turnPlayer) {
    return Ov002_ScanPlayerMonsterEffects(1 - turnPlayer, 0x1487);
}
