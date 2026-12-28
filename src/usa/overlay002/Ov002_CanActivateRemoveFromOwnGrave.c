#include "../game/ov002_effect.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateRemoveFromOwnGrave(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, previous);
}
