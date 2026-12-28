#include "game/ov002_effect_cards.h"

extern int Ov002_ScanPlayerBackRowEffects(int player, int cardId);

int Ov002_EndPhaseTheFirstSarcophagus(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, THE_FIRST_SARCOPHAGUS);
}
