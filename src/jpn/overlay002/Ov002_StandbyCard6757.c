#include "../game/ov002_tables.h"
#include "../game/ov002_events.h"

int Ov002_StandbyCard6757(int turnPlayer) {
    return Ov002_ScanStandbyMonsterEffects(1 - turnPlayer, 0x1a65);
}
