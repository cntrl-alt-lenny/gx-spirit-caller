#include "game/ov002_effect_cards.h"

extern int Ov002_ScanPlayerBackRowEffects(int player, int cardId);

int Ov002_EndPhaseBottomlessShiftingSand(int turnPlayer) {
    return Ov002_ScanPlayerBackRowEffects(1 - turnPlayer, BOTTOMLESS_SHIFTING_SAND);
}
