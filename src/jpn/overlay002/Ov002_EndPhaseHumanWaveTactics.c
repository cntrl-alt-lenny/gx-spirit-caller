#include "game/card_ids.h"

extern int Ov002_ScanBothBackRowEffects(int cardId);

int Ov002_EndPhaseHumanWaveTactics(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(HUMAN_WAVE_TACTICS);
}
