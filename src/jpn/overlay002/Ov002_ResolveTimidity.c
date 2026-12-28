#include "../game/ov002_effect.h"

/* Ov002_ResolveTimidity: clone of Ov002_ResolveColdWave.
 */

extern void Ov002_AddPlayerEffect(int player, int b, int c, int d);

int Ov002_ResolveTimidity(Ov002Effect *p) {
    Ov002_AddPlayerEffect(0, p->id, 0x11, 0);
    return 0;
}
