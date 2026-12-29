#include "../game/ov002_effect.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"

typedef unsigned short u16;

int Ov002_ResolveDonZaloog(Ov002Effect *self) {
    switch (self->targets[2]) {
    case 1:
        Ov002_RequestRandomDiscard(1 - self->player, 1, 1);
        break;
    case 2:
        Ov002_SendDeckTopToGrave(1 - self->player, 2, 1);
        break;
    }
    return 0;
}
