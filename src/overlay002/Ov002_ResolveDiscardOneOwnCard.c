#include "game/ov002_effect.h"
#include "game/ov002_request.h"

int Ov002_ResolveDiscardOneOwnCard(Ov002Effect *effect) {
    Ov002_RequestDiscard(effect->player, 1, 0, 0);
    return 0;
}
