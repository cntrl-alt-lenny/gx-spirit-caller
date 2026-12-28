#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveDestroyOnActivationRecheck(Ov002Effect *effect, Ov002Effect *previous) {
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
    Ov002_DestroySlot(effect, details->player, details->slot);
    return 0;
}
