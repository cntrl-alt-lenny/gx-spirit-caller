#include "../game/ov002_effect.h"
struct ce288 {
    char _a[1156];
    int f1156;
};

extern struct ce288 gOv002_Chain;
extern Ov002Effect gOv002_ChainLinks[];
extern unsigned short Ov002_GetTargetSlot(Ov002Effect *effect, int index);

int Ov002_IsSlotTargetedBySlot(int a, int b, unsigned int c, unsigned int d) {
    int i;
    int j;
    Ov002Effect *e;
    unsigned short key;

    i = gOv002_Chain.f1156 - 1;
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
