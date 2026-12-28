#include "game/card_ids.h"

extern int Ov002_ScanPlayerMonsterEffects(int player, int cardId);

int Ov002_EndPhaseSatelliteCannon(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanPlayerMonsterEffects(turnPlayer, SATELLITE_CANNON);
}
