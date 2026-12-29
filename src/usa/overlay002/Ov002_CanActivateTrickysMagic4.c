#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon_rules.h"

typedef unsigned short u16;
struct S0220919c { u16 f0; u16 bit0:1; u16 idx:5; u16 rest:10; };
int Ov002_CanActivateTrickysMagic4(struct S0220919c *self) {
    if (!Ov002_CanSlotGoToGrave(self->bit0, self->idx)) return 0;
    if (!Ov002_CanSpecialSummon(self->bit0)) return 0;
    if (!Ov002_IsSummonTypeAndAttributeAllowed(self->bit0, TRICKY_TOKEN)) return 0;
    if (Ov002_CountMonsters(1 - self->bit0)) {
        int a = Ov002_CountMonsters(1 - self->bit0);
        int b = Ov002_CountFreeMonsterZones(self->bit0);
        return a <= b + 1;
    }
    return 0;
}
