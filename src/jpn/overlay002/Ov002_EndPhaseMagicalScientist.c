#include "game/card_ids.h"

extern int Ov002_ReturnEndPhaseMonsters(unsigned int turnPlayer, unsigned short effectId);

int Ov002_EndPhaseMagicalScientist(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_ReturnEndPhaseMonsters(turnPlayer, MAGICAL_SCIENTIST);
}
