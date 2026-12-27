/* At step 0x80, require the targeted copy to be in the player's graveyard. */
#include "ov002_core.h"

extern int Ov002_GetTargetCopy(void *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ResolveSummonFilteredDeckChoice(void *effect, int b);

int Ov002_ResolveOverDestiny(void *arg0, int arg1) {
    struct Ov002Self *self = (struct Ov002Self *)arg0;
    int t;
    int v;

    if (CE288->f_5a8 == 0x80) {
        t = Ov002_GetTargetCopy(arg0, 0);
        v = Ov002_FindInGrave(self->b0, t);
        if (v < 0) return 0;
    }
    return Ov002_ResolveSummonFilteredDeckChoice(arg0, arg1);
}
