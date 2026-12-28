#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov002_ResolveSkipOpponentDraw(Ov002Effect *effect) {
    Ov002_QueueSetPlayerFlag(1 - effect->player, 0, 1);
    return 0;
}
