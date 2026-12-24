#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_GetSlotCardId(int a0, int a1);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);

int func_ov002_02267b1c(int player) {
    while (data_ov002_022cf08c.scanIndex < 10) {
        int id = player ^ (data_ov002_022cf08c.scanIndex / 5);
        unsigned slot = data_ov002_022cf08c.scanIndex % 5 + 5;
        if (Ov002_IsCardActiveAt(id, slot, 0x1539)) {
            Ov002CardWord *f = &data_ov002_022cf08c.players[id & 1].slots[slot].card;
            unsigned packed = ((unsigned)(id << 31) & 0x80000000) | 0x4200000 | ((slot << 16) & 0x1f0000) | (unsigned short)Ov002_GetSlotCardId(id, slot);
            func_ov002_021e2fc4(packed, (unsigned short)(f->index * 2 + f->player), 0);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
        data_ov002_022cf08c.scanIndex++;
    }
    return 1;
}
