/* Ov002_ResolveKuriboh: post a 0x27 event (high bit = self bit0). */
#include "ov002_core.h"
int Ov002_ResolveKuriboh(struct Ov002Self *self) {
    Ov002_QueueCommand((u16)((self->b0 ? 0x8000 : 0) | 0x27), 0, 0, 0);
    return 0;
}
