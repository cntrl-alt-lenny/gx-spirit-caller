#include "../game/ov002_effect.h"

/* Ov002_ResolveColdWave: clone of Ov002_ResolveReverseTrap with constant 0x11.
 */

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveColdWave(Ov002Effect *p) {
    Ov002_AddPlayerEffect(0, p->id, 0x11, 0);
    return 0;
}
