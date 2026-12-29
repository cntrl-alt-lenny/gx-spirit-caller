#include "../game/ov002_chain.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_request.h"

/* Has the opponent choose a Tribute, if they have one. */
int Ov002_ResolveShareThePain(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_CountTributableMonstersExcept(1 - effect->player, -1) == 0) {
        return 0;
    }
    Ov002_RequestTributeChoice(1 - effect->player, 0xffff, 1);
    return 0;
}
