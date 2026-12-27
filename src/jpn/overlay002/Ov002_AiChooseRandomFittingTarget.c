#include "../game/ov002_ai.h"

extern int Ov002_Random(int upperBound);
extern int Ov002_EffectFitsSlot(void *effect, int player, int slot);
extern void Ov002_AddTarget(void *effect, int player, int slot);

int Ov002_AiChooseRandomFittingTarget(Ov002Effect *effect, int player) {
    int slots[FIELD_SLOT + 1];
    int i;
    int k, slot, attempt;

    for (i = 0; i <= FIELD_SLOT; i++) {
        slots[i] = i;
    }
    for (i = FIELD_SLOT; i > 0; i--) {
        int j = Ov002_Random(i + 1);
        int swap = slots[i];
        slots[i] = slots[j];
        slots[j] = swap;
    }
    for (attempt = 0; attempt < 2; attempt++) {
        for (k = 0; k <= FIELD_SLOT; k++) {
            slot = slots[k];
            if (Ov002_EffectFitsSlot(effect, player, slot)) {
                Ov002_AddTarget(effect, player, slot);
                return 1;
            }
        }
        player ^= 1;
    }
    return 0;
}
