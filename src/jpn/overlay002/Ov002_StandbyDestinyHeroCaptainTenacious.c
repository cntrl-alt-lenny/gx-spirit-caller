#include "../game/ov002_tables.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_StandbyDestinyHeroCaptainTenacious(
        int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, DESTINY_HERO_CAPTAIN_TENACIOUS);
}
