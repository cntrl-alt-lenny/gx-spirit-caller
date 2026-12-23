#include "game/ov002_duel.h"

extern int func_ov002_021baca8(int a0, int a1, int a2);
extern int func_ov002_021b9ecc(int a0, int a1);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);

int func_ov002_02267c04(int player) {
    while (data_ov002_022cf16c.scanIndex < 10) {
        int id = player ^ (data_ov002_022cf16c.scanIndex / 5);
        unsigned slot = data_ov002_022cf16c.scanIndex % 5 + 5;
        if (func_ov002_021baca8(id, slot, 0x1539)) {
            Ov002CardWord *f = &data_ov002_022cf16c.players[id & 1].slots[slot].card;
            unsigned packed = ((unsigned)(id << 31) & 0x80000000) | 0x4200000 | ((slot << 16) & 0x1f0000) | (unsigned short)func_ov002_021b9ecc(id, slot);
            func_ov002_021e30b4(packed, (unsigned short)(f->index * 2 + f->player), 0);
            data_ov002_022cf16c.scanIndex++;
            return 0;
        }
        data_ov002_022cf16c.scanIndex++;
    }
    return 1;
}
