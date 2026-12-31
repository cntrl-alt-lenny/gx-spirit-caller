/* Return -1 if Ov002_CanActivateWithListableCard fails. */
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartDarkMagicianOfChaos(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateWithListableCard(effect, previous) == 0) {
        return -1;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
