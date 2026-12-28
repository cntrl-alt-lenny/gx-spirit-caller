#include "../game/ov002_effect.h"

extern int Ov002_DrawCards(int player, int count);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov002_ResolveNecklaceOfCommand(Ov002Effect *self) {
    switch (self->targets[2]) {
    case 1:
        Ov002_DrawCards(self->player, 1);
        break;
    case 2:
        Ov002_RequestRandomDiscard(1 - self->player, 1, 1);
        break;
    }
    return 0;
}
