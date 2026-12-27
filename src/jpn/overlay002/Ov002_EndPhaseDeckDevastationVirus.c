#include "game/card_ids.h"

extern int Ov002_UpdateEndPhaseTurnCounter(int player, int effectId, int duration);

int Ov002_EndPhaseDeckDevastationVirus(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_UpdateEndPhaseTurnCounter(turnPlayer, DECK_DEVASTATION_VIRUS, 3);
}
