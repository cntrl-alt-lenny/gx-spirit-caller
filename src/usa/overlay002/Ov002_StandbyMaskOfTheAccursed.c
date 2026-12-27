#include "game/card_ids.h"

extern int Ov002_ScanStandbySpellTrapEffects(int player, int cardId);

int Ov002_StandbyMaskOfTheAccursed(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ScanStandbySpellTrapEffects(turnPlayer, MASK_OF_THE_ACCURSED);
}
