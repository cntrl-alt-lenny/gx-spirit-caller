#include "ov002_core.h"

extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int limit, int self,
        int other);

int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4) {
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    return Ov002_QueueChangePosition(player, idx, arg3, arg4, self->f0, player != self->b0);
}
