#include "../game/ov002_effect.h"

extern int Ov002_GoesToGrave(int copy);

int Ov002_CanActivateKingOfTheSwamp(Ov002Effect *effect) {
    return Ov002_GoesToGrave(effect->copy) != 0;
}
