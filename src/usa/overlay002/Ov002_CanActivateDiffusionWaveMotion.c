#include "../game/ov002_turn_view.h"
#include "ov002_core.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"

#include "../game/ov002_effect.h"

int Ov002_CanActivateDiffusionWaveMotion(Ov002Effect *self) {
    int result;

    result = Ov002_CountMonsters(1 - self->player);
    if (result == 0) {
        return 0;
    }
    if (data_ov002_022d008c.phase != 2) {
        return 0;
    }
    result = Ov002_CanStillEnterBattlePhase(self->player);
    return (result != 0) ? 1 : 0;
}
