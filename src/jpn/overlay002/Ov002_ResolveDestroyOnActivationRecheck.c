#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern int Ov002_RunCanActivateTest(void *effect, int context);
extern int Ov002_DestroySlot(int, int, int);

int Ov002_ResolveDestroyOnActivationRecheck(Ov002Effect *effect, int previous) {
    Ov002AiEventDetail *details = (Ov002AiEventDetail *)&effect->value;
    Ov002CardWord *slot = &SLOT(effect->player, effect->slot).card;

    if (effect->copy != slot->player + (slot->index << 1)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_RunCanActivateTest(effect, previous) == 0) {
        return 0;
    }
    Ov002_DestroySlot((int)effect, details->player, details->slot);
    return 0;
}
