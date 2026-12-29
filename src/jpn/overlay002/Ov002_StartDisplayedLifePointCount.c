#include "../game/ov002_status.h"

void Ov002_StartDisplayedLifePointCount(Ov002StatusPanel *self, int side, int target) {
    self->remaining[side] = target - self->lifePoints[side];
    self->changeMode = LIFE_SET_TOTAL;
    self->changeTimer = LIFE_COUNT_START;
}
