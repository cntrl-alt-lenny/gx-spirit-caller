#include "../game/ov002_effect.h"
#include "../game/ov002_leave_field.h"

int Ov002_CanActivateKingOfTheSwamp(Ov002Effect *effect) {
    return Ov002_GoesToGrave(effect->copy) != 0;
}
