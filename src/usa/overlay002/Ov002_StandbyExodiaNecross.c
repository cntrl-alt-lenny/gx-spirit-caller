#include "game/card_ids.h"

extern int Ov002_ScanStandbyMonsterEffects(int player, int cardId);

int Ov002_StandbyExodiaNecross(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbyMonsterEffects(turnPlayer, EXODIA_NECROSS);
}
