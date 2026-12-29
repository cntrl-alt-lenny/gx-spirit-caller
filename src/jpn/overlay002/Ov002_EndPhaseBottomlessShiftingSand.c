#include "game/ov002_effect_cards.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseBottomlessShiftingSand(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, BOTTOMLESS_SHIFTING_SAND);
}
