#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseCard6858(int turnPlayer) {
    return Ov002_ScanPlayerMonsterEffects(1 - turnPlayer, 0x1aca);
}
