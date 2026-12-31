#include "../game/ov002_battle.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

typedef unsigned short u16;

int Ov002_CanActivateMagicalArmShield(Ov002Effect *self) {
    if (self->event != 0x12) {
        return 0;
    }
    if (self->value == 0) {
        return 0;
    }
    if (gOv002_Battle.player == self->player) {
        return 0;
    }
    if (Ov002_CountMonsters(self->player) == 0) {
        return 0;
    }
    return Ov002_CountFreeMonsterZonesFor(self, self->player) != 0;
}
