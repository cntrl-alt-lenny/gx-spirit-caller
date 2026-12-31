#include "../game/ov002_turn_view.h"
#include "../game/ov002_duel_info.h"
#include "../game/ov002_effect.h"

/* Both player bits come from locationFlags at offset 2. */
#include "ov002_core.h"

int Ov002_IsRemoteEffect(Ov002Effect *self) {
    if (data_ov002_022d008c.linked == 0) {
        return 0;
    }
    return gOv002_DuelInfo.localPlayer != (self->player ^ self->swapPlayer);
}
