#include "../game/ov002_events.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseCard6687(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothMonsterEffects(turnPlayer, 0x1a1f);
}
