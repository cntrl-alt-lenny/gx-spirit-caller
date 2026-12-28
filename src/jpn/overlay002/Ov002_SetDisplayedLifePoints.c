#include "../game/ov002_status.h"

void Ov002_SetDisplayedLifePoints(Ov002StatusPanel *self, int side, int lifePoints) {
    self->remaining[side] = lifePoints - self->lifePoints[side];
    self->changeMode = LIFE_SET_TOTAL;
    self->changeTimer = LIFE_COUNT_START;
}
