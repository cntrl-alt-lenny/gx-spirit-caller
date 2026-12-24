#include "game/ov002_duel.h"

extern void Ov002_QueueCommand(unsigned short a, unsigned short b,
                               unsigned short c, unsigned short d);
void func_ov002_021d677c(int arg0, int arg1) {
    Ov002Player *s = &data_ov002_022cf16c.players[arg0 & 1];
    if (s->slots[arg1].card.id == 0)
        return;
    Ov002_QueueCommand((unsigned short)((arg0 ? 0x8000 : 0) | 0x35),
                        (unsigned short)arg1,
                        (unsigned short)(data_ov002_022cf16c.players[arg0 & 1].slots[arg1].active == 0), 4);
}
