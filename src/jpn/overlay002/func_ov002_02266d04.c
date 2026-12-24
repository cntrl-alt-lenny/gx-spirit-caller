#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_GetSlotCardId(int a0, int a1);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);

int func_ov002_02266d04(int player) {
    unsigned int i;
    i = data_ov002_022cf08c.scanIndex;
    if (i < 10) {
        do {
            int side = player ^ (i / 5);
            int idx = i % 5;
            if (Ov002_IsCardActiveAt(side, idx, 0x1690) != 0) {
                Ov002CardWord *s = &data_ov002_022cf08c.players[side & 1].slots[idx].card;
                int id = Ov002_GetSlotCardId(side, idx);
                unsigned sign = side << 31;
                unsigned field = idx << 16;
                unsigned short param = s->index * 2 + s->player;
                unsigned packed;
                sign &= 0x80000000;
                sign |= 0x4200000;
                field &= 0x1f0000;
                packed = sign | field;
                packed |= (unsigned short)id;
                func_ov002_021e2fc4(packed, param, 0);
                i = data_ov002_022cf08c.scanIndex;
                data_ov002_022cf08c.scanIndex = i + 1;
                return 0;
            }
            i = data_ov002_022cf08c.scanIndex + 1;
            data_ov002_022cf08c.scanIndex = i;
        } while (i < 10);
    }
    return 1;
}
