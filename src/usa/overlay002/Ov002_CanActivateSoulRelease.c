#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);

int Ov002_CanActivateSoulRelease(Ov002Effect *effect) {
    if (Ov002_CanRemoveFromGrave(effect->player, 0) && DUEL.players[0].graveCount) {
        return 1;
    }
    if (Ov002_CanRemoveFromGrave(effect->player, 1) && DUEL.players[1].graveCount) {
        return 1;
    }
    return 0;
}
