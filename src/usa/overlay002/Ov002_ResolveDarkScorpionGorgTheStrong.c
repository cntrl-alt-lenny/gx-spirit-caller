#include "../game/ov002_effect.h"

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
