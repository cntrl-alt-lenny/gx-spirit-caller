#include "../game/ov002_duel.h"

struct Self0220c0b8 {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
};

extern int func_ov002_021ca5b8(int arg0, int arg1);
extern int func_ov002_02253600(int player, int arg1, int arg2);

int func_ov002_0220bfc8(struct Self0220c0b8 *self) {
    int i;
    if (func_ov002_021ca5b8(self->side, self->side) == 0)
        return 0;
    i = 0;
    if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
        do {
            if (func_ov002_02253600(self->side, self->id, i) != 0)
                return 1;
            i++;
        } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
    }
    return 0;
}
