#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"

int Ov002_EndPhaseCrushCardVirus(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_UpdateEndPhaseTurnCounter(turnPlayer, CRUSH_CARD_VIRUS, 3);
}
