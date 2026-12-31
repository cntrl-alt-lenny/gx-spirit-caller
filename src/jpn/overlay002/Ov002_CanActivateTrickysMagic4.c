#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon_rules.h"

typedef unsigned short u16;

int Ov002_CanActivateTrickysMagic4(Ov002Effect *self) {
    if (!Ov002_CanSlotGoToGrave(self->player, self->slot)) {
        return 0;
    }
    if (!Ov002_CanSpecialSummon(self->player)) {
        return 0;
    }
    if (!Ov002_IsSummonTypeAndAttributeAllowed(self->player, TRICKY_TOKEN)) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - self->player)) {
        int a = Ov002_CountMonsters(1 - self->player);
        int b = Ov002_CountFreeMonsterZones(self->player);
        return a <= b + 1;
    }
    return 0;
}
