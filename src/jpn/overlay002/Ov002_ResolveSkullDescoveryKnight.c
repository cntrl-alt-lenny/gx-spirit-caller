#include "../game/ov002_effect.h"

/* Ov002_ResolveSkullDescoveryKnight: countdown loop `while (o->value-- != 0) arg1--;`
 * then tail-call Ov002_ResolveNegateAndDestroyAcrossAreas(o, arg1). The compiler hoists the
 * first read+decrement+test ahead of the loop (peels the while-test),
 * matching the raw disassembly's pre-loop read/store/cmp block. */
extern int Ov002_ResolveNegateAndDestroyAcrossAreas(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveSkullDescoveryKnight(Ov002Effect *o, Ov002Effect *arg1) {
    while (o->value-- != 0) {
        arg1--;
    }
    return Ov002_ResolveNegateAndDestroyAcrossAreas(o, arg1);
}
