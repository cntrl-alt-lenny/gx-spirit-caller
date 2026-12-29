#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_start_effect.h"
#include "../game/ov002_summon_rules.h"

int Ov002_StartOptionalTributeAllOwnMonsters(Ov002Effect *self, Ov002Effect *previous) {
    int result;
    int count;
    int i;

    if (Ov002_CanTributeAllOrUseCopyEffect(self, previous) == 0) {
        return -1;
    }
    result = Ov002_StartOptionalActivation(self, previous);
    if (result == 1) {
        count = 0;
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (Ov002_GetSlotType(self->player, i) == 0x11) {
                count++;
            }
        }
        Ov002_TributeOwnSlots(self->player, 0x1f << (self->player << 4));
        self->targets[0] = count;
    }
    return result;
}
