#include "../game/ov002_battle.h"
#include "../game/ov002_effect.h"

/* Ov002_CanActivateFairyBox: identical body shape to 022015cc -- kind==0x12,
 * +0x14 !=0, then global word != self bit0. */
typedef unsigned short u16;

int Ov002_CanActivateFairyBox(Ov002Effect *self) {
    if (self->event != 0x12) {
        return 0;
    }
    if (self->value == 0) {
        return 0;
    }
    return gOv002_Battle.player != self->player;
}
