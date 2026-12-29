#include "game/ov002_ai_cards.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"

int Ov002_EndPhaseEctoplasmer(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(ECTOPLASMER);
}
