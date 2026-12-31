#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateWithThreeCopiesAndTwoFits(Ov002Effect *self) {
    if (Ov002_CountFaceUpCardsOf(self->player, self->id) != 3) {
        return 0;
    }
    return Ov002_CountFittingSlots(self) >= 2;
}
