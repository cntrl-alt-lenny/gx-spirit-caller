#include "ov002_core.h"

extern int Card_GetFlipKind(int id);

int Ov002_AiRepliesWithAssaultOnGHQ(struct Ov002Self *self) {
    int k;
    int off;
    for (off = k = 0; k < 5; k++) {
        char *row = (char *)data_ov002_022cf16c + (self->b0 & 1) * 0x868 + off;
        struct Ov002Slot *slotp = (struct Ov002Slot *)(row + 0x30);
        int id = slotp->id;
        if (*(u16 *)(row + 0x38) != 0) {
            if (Card_GetFlipKind(id) != 0)
                return 1;
        }
        off += 0x14;
    }
    return 0;
}
