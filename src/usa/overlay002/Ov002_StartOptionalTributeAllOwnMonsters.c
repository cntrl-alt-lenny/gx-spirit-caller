#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"

extern int Ov002_CanTributeAllOrUseCopyEffect(Ov002Effect *self, Ov002Effect *unusedPrevious);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_TributeOwnSlots(int player, int mask);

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
