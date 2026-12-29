#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithBlindDestruction(Ov002Effect *effect) {
    if (Ov002_AiIsOpponentsEndPhase(effect)) {
        int opposingMonsters = Ov002_CountMonsters(1 - effect->player);
        int ownMonsters = Ov002_CountMonsters(effect->player);
        return opposingMonsters > ownMonsters;
    }
    return 0;
}
