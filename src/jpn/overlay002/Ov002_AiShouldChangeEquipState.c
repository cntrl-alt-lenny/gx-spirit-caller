#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_AiShouldChangeEquipState(Ov002Effect *effect) {
    int i;

    if (effect->slot >= 5) {
        if ((Ov002_GetEquippedSlot(effect->player, effect->slot) & 0xff) == effect->player) {
            return 0;
        }
    } else {
        if (EFFECTS.eventCount != 0) {
            return 0;
        }
        for (i = 0; i <= 10; i++) {
            if (Ov002_GetSlotLinkKind(effect->player, effect->slot, effect->player, i) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
