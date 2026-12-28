#include "../game/ov002_effect.h"

/* Both player bits come from locationFlags at offset 2. */
#include "ov002_core.h"

extern int gOv002_DuelInfo[];

int Ov002_IsRemoteEffect(Ov002Effect *self) {
    if (D016C->f_d0c == 0)
        return 0;
    return gOv002_DuelInfo[1] != (self->player ^ self->swapPlayer);
}
