#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_leave_field.h"

int Ov002_EndPhaseWildNaturesRelease(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, WILD_NATURE_S_RELEASE);
}
