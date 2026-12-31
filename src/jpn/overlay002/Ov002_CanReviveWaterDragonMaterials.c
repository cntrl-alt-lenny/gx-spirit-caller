#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "ov002_core.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_materials.h"

typedef int (*Fn1)(int);

int Ov002_CanReviveWaterDragonMaterials(Ov002Effect *self, Ov002Effect *unused1) {
    if (Ov002_CountFreeMonsterZonesFor(self, self->player) < 3) {
        return 0;
    }
    if (((Fn1)Ov002_CanSpecialSummon)(self->player) == 0) {
        return 0;
    }
    if (Ov002_CountListableCards(self->player, self->id, HYDROGEDDON) < 2) {
        return 0;
    }
    return Ov002_CountListableCards(self->player, self->id, OXYGEDDON) >= 1;
}
