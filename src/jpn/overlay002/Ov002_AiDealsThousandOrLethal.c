#include "../game/ov002_effect.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_costs.h"

int Ov002_AiDealsThousandOrLethal(Ov002Effect *effect) {
    int values[2];
    int index;
    int value;
    int total;

    Ov002_ComputeEffectLifePointChanges(effect, values);
    index = 1 - effect->player;
    value = values[index];
    if (value <= - 1000) {
        return 1;
    }
    total = DUEL.players[index & 1].lifePoints;
    total += value;
    return total <= 0;
}
