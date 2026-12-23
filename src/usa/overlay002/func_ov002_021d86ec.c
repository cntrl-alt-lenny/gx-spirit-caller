#include "../game/ov002_duel.h"
#include "ov002_core.h"
void func_ov002_021d86ec(int arg0) {
    int flag = arg0 ? 0x8000 : 0;
    Ov002Player *row = &data_ov002_022cf08c.players[arg0 & 1];
    func_ov002_021d46ac((u16)(flag | 0x29), 0xd, (u16)(row->deck[0].index * 2 + row->deck[0].player), 0);
}
