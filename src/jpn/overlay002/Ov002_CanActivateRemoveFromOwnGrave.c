#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int, int);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, int);

int Ov002_CanActivateRemoveFromOwnGrave(Ov002Effect *effect, int context) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, context);
}
