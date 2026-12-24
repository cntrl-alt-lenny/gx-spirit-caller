#include "../game/ov002_duel.h"

struct Ent { u16 pad; u16 side:1; u16 rest:15; };

extern int Ov002_CountActiveCardsOf(int side, int id, int index);
extern int func_ov002_0227c588(int side, int mode, int id);
extern int func_ov002_0227da20(int id, int a, int b);
int Ov002_AiUsesCardDestruction(struct Ent *self) {
    u32 i;
    int count = 0;
    u32 id;
    if (data_ov002_022cf08c.players[(1 - self->side) & 1].handCount < 3)
        return 0;
    if (Ov002_CountActiveCardsOf(self->side, 0x1306, -1) != 0)
        return 1;
    i = 0;
    if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
      do {
        id = data_ov002_022cf08c.players[self->side & 1].hand[i].id;
        if (func_ov002_0227c588(self->side, 1, (u16)id) != 0)
            return 0;
        if (func_ov002_0227da20(id, 0, 0) != 0)
            count++;
        i++;
      } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
    }
    if (data_ov002_022cf08c.players[(1 - self->side) & 1].handCount >= 5)
        return 1;
    return count > 0;
}
