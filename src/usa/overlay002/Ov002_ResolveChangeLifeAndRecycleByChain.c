#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnSlotToHand(int, int, int);
extern int Ov002_ReturnSlotToDeck(int, int, int);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2ae4(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ResolveLifePointChanges(void *effect, int);

int Ov002_ResolveChangeLifeAndRecycleByChain(Ov002Effect *effect, int previous) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_ResolveLifePointChanges(effect, previous);
        return 0x7f;
    case 0x7f: {
        Ov002CardWord *slot = &SLOT(effect->player, effect->slot).card;
        if (effect->copy != COPY_AT(slot)) {
            return 0;
        }
        if (EFFECTS.current == 0) {
            return 0;
        }
        func_ov002_021e2ae4();
        if (EFFECTS.current + 1 >= 4) {
            Ov002_ReturnSlotToHand((int)effect, effect->player, effect->slot);
        } else {
            Ov002_ReturnSlotToDeck((int)effect, effect->player, effect->slot);
            Ov002_QueueDeckShuffle(effect->copy & 1);
        }
        func_ov002_021e2b6c();
        return 0;
    }
    }
    return 0;
}
