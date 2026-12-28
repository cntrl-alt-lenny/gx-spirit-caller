#include "../game/ov002_ai.h"

extern int Ov002_AiIsOpponentsEndPhase(Ov002Effect *effect);
extern int Ov002_CountMonsters(int player);

int Ov002_AiRepliesWithBlindDestruction(Ov002Effect *effect) {
    if (Ov002_AiIsOpponentsEndPhase(effect)) {
        int opposingMonsters = Ov002_CountMonsters(1 - effect->player);
        int ownMonsters = Ov002_CountMonsters(effect->player);
        return opposingMonsters > ownMonsters;
    }
    return 0;
}
