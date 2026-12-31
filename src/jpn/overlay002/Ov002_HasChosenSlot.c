#include "../game/ov002_effect.h"
#include "../game/ov002_field.h"

typedef unsigned char u8;

int Ov002_HasChosenSlot(Ov002Effect *effect, u32 player, u32 slot) {
    int i;

    for (i = 0; i < effect->targetCount; i++) {
        if ((u16)((u8)player | ((u8)slot << 8)) == Ov002_GetTargetSlot(effect, i)) {
            return 1;
        }
    }
    return 0;
}
