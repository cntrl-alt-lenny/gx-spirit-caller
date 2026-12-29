#include "../game/ov002_tables.h"
#include "../game/ov002_events.h"

int Ov002_StandbyCard4976(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, 0x1370);
}
