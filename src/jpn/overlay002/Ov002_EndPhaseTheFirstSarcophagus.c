#include "game/ov002_effect_cards.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseTheFirstSarcophagus(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, THE_FIRST_SARCOPHAGUS);
}
