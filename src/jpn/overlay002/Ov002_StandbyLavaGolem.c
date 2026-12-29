#include "../game/ov002_tables.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_StandbyLavaGolem(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, LAVA_GOLEM);
}
