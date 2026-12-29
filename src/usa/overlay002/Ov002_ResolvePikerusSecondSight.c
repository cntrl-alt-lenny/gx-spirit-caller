#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolvePikerusSecondSight(Ov002Effect *self) {
    unsigned char countdown = (TURN.turnPlayer == self->player) + 2;
    Ov002_QueueAddPlayerEffect(1 - self->player, self->id, (u16)((countdown << 4) | 1), 0);
    return 0;
}
