#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"

int Ov002_EndPhasePikerusSecondSight(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_UpdateEndPhaseTurnCounter(turnPlayer, PIKERU_S_SECOND_SIGHT, 2);
}
