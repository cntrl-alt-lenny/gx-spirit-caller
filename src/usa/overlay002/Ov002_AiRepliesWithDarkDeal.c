#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; u16 rest:15; };

extern int func_ov002_0227da20(int id, int flag, int enabled);
int Ov002_AiRepliesWithDarkDeal(struct Self *self) {
    u32 i = 0;
    if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
        do {
            if (func_ov002_0227da20(data_ov002_022cf08c.players[self->side & 1].hand[i].id, 0, 1)) return 1;
            i++;
        } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
    }
    return 0;
}
