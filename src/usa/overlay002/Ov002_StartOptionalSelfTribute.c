/* Only result 1 proceeds to the tribute. Pass other results back unchanged. */

#include "../game/ov002_effect.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartOptionalSelfTribute(Ov002Effect *effect, Ov002Effect *previous) {
    int n = Ov002_StartOptionalActivation(effect, previous);
    if (n != 1) {
        return n;
    }
    return Ov002_StartTributeSelf(effect, previous);
}
