#include "game/ov002_effect.h"
#include "game/ov002_choose_targets.h"
#include "game/ov002_player.h"
#include "game/ov002_queue.h"

/* Destroys the target. The player then misses the next draw. */
int Ov002_ResolveOfferingsToTheDoomed(Ov002Effect *effect) {
    Ov002_TryDestroyFirstTarget(effect);
    Ov002_QueueSetPlayerFlag(effect->player, PLAYER_SKIP_DRAW_BIT, 1);
    return 0;
}
