#include "../game/ov002_tables.h"
#include "../game/ov002_events.h"

enum { NEEDLE_WALL = 0x1545 };

int Ov002_StandbyNeedleWall(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, NEEDLE_WALL);
}
