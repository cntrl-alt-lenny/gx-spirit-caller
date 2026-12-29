#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveDestroySelectedSlots(Ov002Effect *effect) {
    Ov002_DestroyValidTargetSlots(effect);
    return 0;
}
