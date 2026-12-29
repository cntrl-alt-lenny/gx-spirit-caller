#include "../game/ov002_tables.h"
#include "../game/ov002_events.h"

int Ov002_StandbyCard5253(int turnPlayer) {
    return Ov002_ScanStandbyMonsterEffects(1 - turnPlayer, 0x1485);
}
