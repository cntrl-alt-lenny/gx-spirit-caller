#include "game/ov002_effect.h"
#include "game/ov002_piles.h"

int Ov002_ResolveMillOneOpponentCard(Ov002Effect *effect) {
    Ov002_SendDeckTopToGrave(1 - effect->player, 1, 1);
    return 0;
}
