#include "game/ov002_decision_cards.h"

extern int Ov002_ScanPlayerMonsterEffects(int player, int cardId);

int Ov002_EndPhaseLittleWinguard(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanPlayerMonsterEffects(turnPlayer, LITTLE_WINGUARD);
}
