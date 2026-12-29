#include "../game/ov002_chain.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithDistinctChainIds(Ov002Effect *effect, Ov002Effect *previous) {
    int i, j;

    if (previous == 0) {
        return 0;
    }
    for (i = EFFECTS.current - 1; i >= 0; i--) {
        u16 id = EFFECTS.links[i].id;
        for (j = i - 1; j >= 0; j--) {
            if (id == EFFECTS.links[j].id) {
                return 0;
            }
        }
    }
    return 1;
}
