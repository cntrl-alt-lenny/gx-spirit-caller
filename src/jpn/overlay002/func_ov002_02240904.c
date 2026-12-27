#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

extern void Ov002_AddTarget(Ov002Effect *effect, unsigned int player, unsigned int slot);

int func_ov002_02240904(Ov002Effect *effect) {
    Ov002AiEventDetail *details = (Ov002AiEventDetail *)&effect->value;

    Ov002_AddTarget(effect, details->player, details->slot);
    return 1;
}
