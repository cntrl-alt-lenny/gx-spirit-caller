#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"

int Ov002_EndPhaseFakeHero(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ReturnEndPhaseMonsters(turnPlayer, FAKE_HERO);
}
