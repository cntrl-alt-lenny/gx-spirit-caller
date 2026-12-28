#include "../game/ov002_effect.h"

typedef unsigned char u8;

extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);

/* Reading targetCount directly drops the halfword load and shifts. */
#define TARGET_COUNT(effect) ((int)((u32)(*(u16 *)((char *)(effect) + 6) << 24) >> 24))

int Ov002_HasChosenSlot(Ov002Effect *effect, u32 player, u32 slot) {
    int i;
    u16 key;
    u8 playerByte, slotByte;
    i = 0;
    if (TARGET_COUNT(effect) > 0) {
        playerByte = player;
        slotByte = slot;
        key = (u16)(playerByte | (slotByte << 8));
        do {
            if (key == Ov002_GetTargetSlot(effect, i)) {
                return 1;
            }
            i++;
        } while (i < TARGET_COUNT(effect));
    }
    return 0;
}
