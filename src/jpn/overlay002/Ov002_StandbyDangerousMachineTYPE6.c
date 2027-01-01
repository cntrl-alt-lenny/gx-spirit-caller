#include "game/card_ids.h"
#include "../game/ov002_tables.h"
#include "../game/ov002_events.h"

int Ov002_StandbyDangerousMachineTYPE6(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, DANGEROUS_MACHINE_TYPE_6);
}
