#include "game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);

int Ov002_ScanBothBackRowEffects(int arg1) {
    while (data_ov002_022cf16c.scanIndex < 10) {
        int id;
        unsigned slot = data_ov002_022cf16c.scanIndex % 5 + 5;
        id = data_ov002_022cf16c.turnPlayer ^ (data_ov002_022cf16c.scanIndex / 5);
        if (Ov002_IsCardActiveAt(id, slot, arg1)) {
            Ov002CardWord *f = &data_ov002_022cf16c.players[id & 1].slots[slot].card;
            unsigned packed = ((unsigned)(id << 31) & 0x80000000) | 0xa200000 | ((slot << 16) & 0x1f0000) | (unsigned short)arg1;
            if (func_ov002_021e30b4(packed, (unsigned short)(f->index * 2 + f->player), 0)) {
                data_ov002_022cf16c.scanIndex++;
                return 0;
            }
        }
        data_ov002_022cf16c.scanIndex++;
    }
    return 1;
}
