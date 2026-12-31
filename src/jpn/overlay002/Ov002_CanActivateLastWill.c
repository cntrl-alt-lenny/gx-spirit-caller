#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_slot_effects.h"

struct Ov002Effect;

int Ov002_CanActivateLastWill(Ov002Effect *self, struct Ov002Effect *arg) {
    if (arg != 0) {
        return 0;
    }
    if (gOv002_Duel.turnPlayer != self->player) {
        return 0;
    }
    if (gOv002_Duel.flags & 1) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg) == 0) {
        return 0;
    }
    if (!(((gOv002_Duel.players[self->player & 1].slots[PLAYER_EFFECTS].flags >> 25) & 0x7f) & 1)) {
        return 0;
    }
    if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) != 0) {
        return 1;
    }
    return 0;
}
