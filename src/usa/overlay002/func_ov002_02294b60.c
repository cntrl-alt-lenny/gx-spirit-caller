#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 b0:1; u16 rest:15; };

extern int func_ov002_02280594(int a, int b, int c);
extern int *func_ov002_021afa94(void);
extern unsigned int func_0202b854(int id);
/* Original caller leaves the fourth parameter unspecified. */
extern int func_ov002_021c8400(int player, int slot);
int func_ov002_02294b60(struct Self *self) {
    int i;
    int level;
    if (func_ov002_02280594(self->b0, self->f0, 0) >= 0) {
        level = (int)func_0202b854(((unsigned int)*func_ov002_021afa94() << 19) >> 19);
        for (i = 0; i < 5; i++) {
            if (data_ov002_022cf08c.players[self->b0 & 1].slots[i].card.id) {
                if (func_ov002_021c8400(self->b0, i) >= level)
                    return 0;
            }
        }
        return 1;
    }
    return 0;
}
