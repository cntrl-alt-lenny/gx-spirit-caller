#include "../game/ov002_ai.h"

extern int Ov002_AiHasDiscardCandidate(int player);
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);

int Ov002_AiUsesTribeInfectingVirus(Ov002Effect *effect) {
    if (Ov002_AiHasDiscardCandidate(effect->player)) {
        return Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
    }
    return 0;
}
