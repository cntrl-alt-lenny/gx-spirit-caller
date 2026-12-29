#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Request a Graveyard move with source ID zero. The mask is filtered and departures may
 * be redirected to REMOVED. */
void Ov002_SendSlotsWithoutSourceId(Ov002Effect *effect, int mask) {
    unsigned short sourceId = effect->id;
    effect->id = 0;
    Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0);
    effect->id = sourceId;
}
