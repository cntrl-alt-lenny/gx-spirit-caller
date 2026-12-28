#include "game/card_ids.h"

extern int Ov002_ScanBothMonsterEffects(int player, int arg1);

int Ov002_EndPhaseInsectQueen(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanBothMonsterEffects(turnPlayer, INSECT_QUEEN);
}
