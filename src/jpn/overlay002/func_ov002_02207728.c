#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 player:1; u16 rest:15; u16 low:6; u16 field:9; u16 top:1; };
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_021c22cc(int player, int index);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021ca4dc(int arg0);
extern unsigned int func_0202b824(int id);

int func_ov002_02207728(struct Self *self) {
    int i;
    int type;
    if (!func_ov002_021ca1d8(self->player)) return 0;
    if (func_ov002_021b98d4(self->player, self->field) < 0) return 0;
    for (i = 0; i <= 4; i++) {
        if (func_ov002_021c22cc(self->player, i)) {
            type = func_ov002_021c8860(self->player, i);
            switch (type) { case 11: case 12: case 16: return 1; }
        }
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[self->player & 1].handCount) {
      do {
        Ov002CardWord *e = &data_ov002_022cf08c.players[self->player & 1].hand[i];
        int id = e->id;
        if (func_ov002_021ca4dc(e->index*2 + e->player)) {
            type = func_0202b824(id);
            switch (type) { case 11: case 12: case 16: return 1; }
        }

    } while (++i < data_ov002_022cf08c.players[self->player & 1].handCount);
    }
    return 0;
}
