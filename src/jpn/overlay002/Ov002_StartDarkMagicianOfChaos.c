/* Return -1 if Ov002_CanActivateWithListableCard fails. */
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_StartDarkMagicianOfChaos(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateWithListableCard(effect, previous) == 0)
        return -1;
    return Ov002_StartOptionalActivation(effect, previous);
}
