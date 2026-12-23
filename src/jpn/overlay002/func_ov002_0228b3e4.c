#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit0 : 1; };
struct List { u16 f0; u16 f2; u16 f4; u16 count : 8; };

extern int func_ov002_0223dda4(struct List *list, int idx);
extern int func_ov002_021b9dec(int player, int kind);
extern int func_0202e204(void);
extern int func_0202e3d8(int x);

int func_ov002_0228b3e4(struct Self *self, struct List *list)
{
    int i;

    if (list == 0) {
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        int v = func_ov002_0223dda4(list, i);
        int player = v & 0xff;
        int kind = ((u16)v >> 8) & 0xff;

        if (player == self->bit0 && kind <= 10) {
            int c = func_ov002_021b9dec(player, kind);
            if (func_0202e204() == 0 && func_0202e3d8(c) != 0) {
                if ((data_ov002_022cf08c.players[player & 1].slots[kind].active & ~((data_ov002_022cf08c.players[player & 1].slots[kind].flags >> 6) & 1)) & ~(((data_ov002_022cf08c.players[player & 1].slots[kind].flags >> 1) | (data_ov002_022cf08c.players[player & 1].slots[kind].flags >> 2)) & 1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
