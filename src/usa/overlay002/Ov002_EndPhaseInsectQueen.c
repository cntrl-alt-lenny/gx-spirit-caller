#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseInsectQueen(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothMonsterEffects(turnPlayer, INSECT_QUEEN);
}
