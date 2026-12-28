#include "../game/ov002_chain.h"

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern void Ov002_RequestTributeChoice(int player, u16 excludedLocation, int options);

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
