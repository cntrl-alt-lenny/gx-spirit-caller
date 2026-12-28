#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_event.h"

int Ov002_ChooseSummonEventSlot(Ov002Effect *effect) {
    Ov002AiEventDetail *details = (Ov002AiEventDetail *)&effect->value;

    Ov002_AddTarget(effect, details->player, details->slot);
    return 1;
}
