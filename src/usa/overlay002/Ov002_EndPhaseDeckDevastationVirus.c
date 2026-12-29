#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"

int Ov002_EndPhaseDeckDevastationVirus(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_UpdateEndPhaseTurnCounter(turnPlayer, DECK_DEVASTATION_VIRUS, 3);
}
