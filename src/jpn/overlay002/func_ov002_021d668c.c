#include "../game/ov002_duel.h"

extern int func_ov002_021d46ac(int a, int b, int c, int d);
void func_ov002_021d668c(int arg0, int arg1) {
    Ov002Player *s = &data_ov002_022cf08c.players[arg0 & 1];
    if (s->slots[arg1].card.id == 0)
        return;
    func_ov002_021d46ac((unsigned short)((arg0 ? 0x8000 : 0) | 0x35),
                        (unsigned short)arg1,
                        (unsigned short)(data_ov002_022cf08c.players[arg0 & 1].slots[arg1].active == 0), 4);
}
