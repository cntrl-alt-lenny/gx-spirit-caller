#include "../game/ov002_effect.h"
#include "../game/ov002_request.h"

int Ov002_StartJowgenTheSpiritualist(Ov002Effect *self) {
    Ov002_RequestRandomDiscard(self->player, 0, 1);
    return 1;
}
