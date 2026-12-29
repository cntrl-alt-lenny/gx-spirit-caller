#include "../game/ov002_effect_steps.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveChangeLifeAndRecycleByChain(Ov002Effect *effect, Ov002Effect *previous) {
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
        Ov002_BeginEventGroupKeepingEvents();
        if (EFFECTS.current + 1 >= 4) {
            Ov002_ReturnSlotToHand(effect, effect->player, effect->slot);
        } else {
            Ov002_ReturnSlotToDeck(effect, effect->player, effect->slot);
            Ov002_QueueDeckShuffle(effect->copy & 1);
        }
        Ov002_EndEventGroup();
        return 0;
    }
    }
    return 0;
}
