/* Add the player effect only if the damage call succeeds. */

#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveMarkOn500Damage(Ov002Effect *self) {
    if (Ov002_DealEffectDamage(self, 1 - self->player, 500)) {
        Ov002_QueueAddPlayerEffect(0, self->id, 1, 0);
    }
    return 0;
}
