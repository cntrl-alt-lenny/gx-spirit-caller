#include "game/ov002_effect.h"
#include "game/ov002_piles.h"

/* The other player draws two cards. */
int Ov002_ResolveTheBistroButcher(Ov002Effect *effect) {
    Ov002_QueueEffectDraw(1 - effect->player, 2);
    return 0;
}
