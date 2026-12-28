/* Ov002_CanActivateSystemDown: two guarded calls, both taking (1 - self->b0); each
 * false result returns 1 early, otherwise return 2. */
#include "ov002_core.h"
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CountInGraveByType(int player, int type);

int Ov002_CanActivateSystemDown(struct Ov002Self *self) {
    if (!Ov002_CanRemoveFromGrave(self->b0, 1 - self->b0)) goto ret1;
    if (!Ov002_CountInGraveByType(1 - self->b0, 7)) goto ret1;
    return 2;
ret1:
    return 1;
}
