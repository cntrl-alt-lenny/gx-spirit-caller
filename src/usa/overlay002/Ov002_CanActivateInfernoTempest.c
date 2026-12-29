#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateInfernoTempest(Ov002Effect *self) {
    if (self->event == EVENT_DAMAGE) {
        if (self->damage.bits.target != self->player) {
            return 0;
        }
        if (0xbb8 > self->damage.bits.amount) {
            return 0;
        }
        if (Ov002_CanRemoveFromGrave(self->player, 0) == 0) {
            return 0;
        }
        if (Ov002_CanRemoveFromGrave(self->player, 1) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}
