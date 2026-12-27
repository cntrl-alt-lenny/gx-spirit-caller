#include "game/card_ids.h"

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyClockTowerPrison(int turnPlayer) {
    return Ov002_ScanStandbySpellTrapEffects(1 - turnPlayer, CLOCK_TOWER_PRISON);
}
