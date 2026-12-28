#include "../game/ov002_status.h"

extern void Ov002_LoadDuelistPortrait(Ov002StatusPanel *self, int side, int expression);

void Ov002_SetDuelistExpression(Ov002StatusPanel *self, int side, int expression) {
    if (expression != self->expressions[side]) {
        Ov002_LoadDuelistPortrait(self, side, expression);
    }
    self->expressionTicks[side] = EXPRESSION_TICKS;
}
