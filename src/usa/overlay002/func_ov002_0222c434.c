#include "../game/ov002_duel.h"

struct hdr { unsigned short pad; unsigned short side : 1; };

extern int func_ov002_0220e66c(void *a, int b);

int func_ov002_0222c434(struct hdr *p, int q) {
    if (data_ov002_022cf08c.players[p->side & 1].slots[10].active == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[p->side & 1].slots[10].card.id != 0x175e) {
        return 0;
    }
    return func_ov002_0220e66c(p, q);
}
