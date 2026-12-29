#include "../game/ov002_chain.h"
#include "../game/ov002_activation.h"

/* Needs the chain index to be 2 or more, then tests the chain's card ids. */
int Ov002_CanActivateMysticalWindTyphoon(Ov002Effect *effect, Ov002Effect *context) {
    if (EFFECTS.current + 1 < 3) {
        return 0;
    }
    return Ov002_CanActivateWithDistinctChainIds(effect, context) != 0;
}
