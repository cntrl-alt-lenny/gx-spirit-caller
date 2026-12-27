#include "game/card_ids.h"

extern int Ov002_DestroyEndPhaseMonsters(unsigned int turnPlayer, int effectId);

int Ov002_EndPhaseArchfiendsRoar(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, ARCHFIEND_S_ROAR);
}
