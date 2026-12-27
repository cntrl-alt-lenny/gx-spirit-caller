#include "ov002_core.h"

extern char data_ov002_022cf16c[];
extern int Ov002_FindLastInGraveById(int player, int code);
extern int func_ov002_021d7d0c(struct Ov002Self *self, unsigned int player, void *card);

int Ov002_ResolveRecoverPolymerization(struct Ov002Self *self) {
    int idx = Ov002_FindLastInGraveById(self->b0, 0x12E5);
    if (idx >= 0) {
        func_ov002_021d7d0c(self, self->b0, data_ov002_022cf16c + (self->b0 & 1) * 0x868 + 0x418 + idx * 4);
    }
    return 0;
}
