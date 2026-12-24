#include "ov002_core.h"

extern int Ov002_CountMonstersInGrave(int b0);
extern int Ov002_GetSlotLevel(int player, int slot);

struct Self02287d94 { unsigned short f0; unsigned short b0 : 1; };

int Ov002_AiRepliesWithSkullLair(struct Self02287d94 *self) {
    int limit;
    int idx;
    limit = Ov002_CountMonstersInGrave(self->b0);
    if (limit == 0) {
        goto ret0;
    }
    for (idx = 0; idx < 5; idx++) {
        int notb0 = 1 - self->b0;
        char *row = (char *)data_ov002_022cf08c + (notb0 & 1) * 0x868 + idx * 20;
        struct Ov002Slot *slot = (struct Ov002Slot *)(row + 0x30);
        int id = slot->id;
        unsigned short flag = *(unsigned short *)(row + 0x38);
        int r;
        if (flag == 0 || id == 0) {
            continue;
        }
        r = Ov002_GetSlotLevel(notb0, idx);
        if (r == 0) {
            continue;
        }
        if (r <= limit) {
            return 1;
        }
    }
ret0:
    return 0;
}
