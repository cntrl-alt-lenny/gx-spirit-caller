#include "game/card_ids.h"

enum { ROYAL_COMMAND = 0x148e };

extern int Ov002_CountActiveCards(int id);
extern int Ov002_DestroyEndPhaseMonsters(unsigned int turnPlayer, int effectId);

int Ov002_EndPhaseSummonerOfIllusions(int turnPlayer) {
    if (Ov002_CountActiveCards(ROYAL_COMMAND) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(FIEND_SKULL_DRAGON) != 0) {
        return 1;
    }
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, SUMMONER_OF_ILLUSIONS);
}
