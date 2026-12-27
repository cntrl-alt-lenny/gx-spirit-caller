#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 player:1; u16 rest:15; u16 low:6; u16 field:9; u16 top:1; };
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021c22cc(int player, int index);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GoesToGrave(int arg0);
extern unsigned int Card_GetType(int id);

int Ov002_CanActivateManticoreOfDarkness(struct Self *self) {
    int i;
    int type;
    if (!Ov002_CanSpecialSummon(self->player)) return 0;
    if (Ov002_FindInGrave(self->player, self->field) < 0) return 0;
    for (i = 0; i <= 4; i++) {
        if (func_ov002_021c22cc(self->player, i)) {
            type = Ov002_GetSlotType(self->player, i);
            switch (type) { case 11: case 12: case 16: return 1; }
        }
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[self->player & 1].handCount) {
      do {
        Ov002CardWord *e = &data_ov002_022cf08c.players[self->player & 1].hand[i];
        int id = e->id;
        if (Ov002_GoesToGrave(e->index*2 + e->player)) {
            type = Card_GetType(id);
            switch (type) { case 11: case 12: case 16: return 1; }
        }

    } while (++i < data_ov002_022cf08c.players[self->player & 1].handCount);
    }
    return 0;
}
