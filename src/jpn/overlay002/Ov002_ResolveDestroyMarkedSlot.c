#include "../game/ov002_effect_steps.h"

extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveDestroyMarkedSlot(Ov002Effect *effect) {
    int location = (int)effect->value;
    int player = (unsigned char)location;
    int slot = (unsigned char)((unsigned short)location >> 8);

    if (Ov002_SlotHasEffect(player, slot, effect->id) != 0) {
        Ov002_DestroySlot(effect, player, slot);
    }
    return 0;
}
