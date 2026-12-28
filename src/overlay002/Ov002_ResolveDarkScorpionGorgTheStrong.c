#include "game/ov002_effect.h"

/* Ov002_ResolveDarkScorpionGorgTheStrong: C-39 — dispatch on fc; case 1 tails a helper
 * (arg passed through -> gotcha 7, keeps the tag temp in r2), case 2
 * feeds 1-bit0 to a helper; return 0. */
typedef unsigned short u16;
extern int Ov002_ResolveReturnTargetToDeck(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_SendDeckTopToGrave(int x, int a, int b);
int Ov002_ResolveDarkScorpionGorgTheStrong(Ov002Effect *self, Ov002Effect *arg) {
    switch (self->targets[2]) {
    case 1:
        return Ov002_ResolveReturnTargetToDeck(self, arg);
    case 2:
        Ov002_SendDeckTopToGrave(1 - self->player, 1, 1);
        break;
    }
    return 0;
}
