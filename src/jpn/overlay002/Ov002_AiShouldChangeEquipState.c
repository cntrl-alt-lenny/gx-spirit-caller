#include "../game/ov002_ai.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

int Ov002_AiShouldChangeEquipState(Ov002Effect *effect) {
    int i;

    if (effect->slot >= 5) {
        if ((Ov002_GetEquippedSlot(effect->player, effect->slot) & 0xff) != effect->player) {
            goto retone;
        }
        return 0;
    }
    if (EFFECTS.eventCount != 0) {
        return 0;
    }
    i = 0;
    do {
        if (Ov002_GetSlotLinkKind(effect->player, effect->slot, effect->player, i) != 0) {
            return 0;
        }
        i++;
    } while (i <= 10);
retone:
    return 1;
}
