#include "game/ov002_duel.h"

extern int func_ov002_021d479c(int a, int b, int c, int d);
void func_ov002_021d677c(int arg0, int arg1) {
    Ov002Player *s = &data_ov002_022cf16c.players[arg0 & 1];
    if (s->slots[arg1].card.id == 0)
        return;
    func_ov002_021d479c((unsigned short)((arg0 ? 0x8000 : 0) | 0x35),
                        (unsigned short)arg1,
                        (unsigned short)(data_ov002_022cf16c.players[arg0 & 1].slots[arg1].active == 0), 4);
}
