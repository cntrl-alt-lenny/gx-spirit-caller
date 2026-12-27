#include "game/card_ids.h"

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyLifeAbsorbingMachine(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, LIFE_ABSORBING_MACHINE);
}
