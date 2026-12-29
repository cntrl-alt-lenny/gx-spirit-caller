#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_slot_effects.h"

int Ov002_IsSlotTargetedBySlot(int a, int b, unsigned int c, unsigned int d) {
    int i;
    int j;
    Ov002Effect *e;
    unsigned short key;

    i = gOv002_Chain.current - 1;
    if (i >= 0) {
        e = &gOv002_ChainLinks[i];
        key = (unsigned char)a | ((unsigned char)b << 8);
        do {
            if (e->player == c && e->slot == d) {
                for (j = 0; j < e->targetCount; j++) {
                    if (key == Ov002_GetTargetSlot(e, j)) {
                        return 1;
                    }
                }
            }
            e--;
        } while (--i >= 0);
    }
    return 0;
}
