#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
    return 0;
}
