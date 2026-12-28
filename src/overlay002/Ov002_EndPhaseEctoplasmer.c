#include "game/ov002_ai_cards.h"

extern int Ov002_ScanBothBackRowEffects(int cardId);

int Ov002_EndPhaseEctoplasmer(int unused, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothBackRowEffects(ECTOPLASMER);
}
