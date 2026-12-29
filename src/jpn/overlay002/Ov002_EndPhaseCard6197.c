#include "../game/ov002_events.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseCard6197(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothMonsterEffects(turnPlayer, 0x1835);
}
