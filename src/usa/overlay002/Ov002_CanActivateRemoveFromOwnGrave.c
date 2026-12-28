#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateRemoveFromOwnGrave(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, context);
}
