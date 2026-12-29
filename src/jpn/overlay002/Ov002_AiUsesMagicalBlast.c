#include "../game/ov002_effect.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesMagicalBlast(Ov002Effect *effect, int unused) {
    int lifeChange[2];
    int opponent;
    int remainingLife;

    Ov002_ComputeEffectLifePointChanges(effect, lifeChange);
    opponent = 1 - effect->player;
    remainingLife = DUEL.players[opponent & 1].lifePoints + lifeChange[opponent];
    if (remainingLife <= 0) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(effect->player, 0x1964, -1) != 0) {
        return 1;
    }
    return Ov002_CountActiveCardsOf(effect->player, 0x1982, -1) != 0;
}
