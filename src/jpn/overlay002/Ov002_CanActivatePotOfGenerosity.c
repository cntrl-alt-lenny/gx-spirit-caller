#include "../game/ov002_effect.h"
#include "../game/ov002_list_actions.h"

/* The source card does not count towards the two cards in hand. */

int Ov002_CanActivatePotOfGenerosity(Ov002Effect *self) {
    return Ov002_CountHandExceptSource(self, self->player) >= 2;
}
