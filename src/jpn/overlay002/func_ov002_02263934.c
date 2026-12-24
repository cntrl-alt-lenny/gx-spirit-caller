#include "../game/ov002_duel.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Card_IsSpirit(int unused0);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02263934(int self) {
    int k;
    if (Ov002_CountActiveCards(0x150e)) return 1;
    for (k = 0; k < 2; k++) {
        int player = self ^ k;
        int i;
        int id;
        char *row = (char *)&data_ov002_022cf08c.players[player & 1];
        for (i = 0; i <= 4; i++, row += 0x14) {
            id = Ov002_GetSlotCardId(player, i);
            if (Card_IsSpirit(id)) {
                unsigned flags = *(unsigned *)(row + 0x40);
                if (((flags >> 16) & 1) || ((flags >> 17) & 1) || ((flags >> 19) & 1)) {
                    unsigned value = *(unsigned short *)(row + 0x38);
                    value &= ~((flags >> 6) & 1);
                    if (value & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                        unsigned packed = ((unsigned)(player << 31) & 0x80000000) | 0xa200000 | ((i << 16) & 0x1f0000) | (unsigned short)id;
                        func_ov002_021e2fc4(packed, (unsigned short)(data_ov002_022cf08c.players[player & 1].slots[i].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[i].card.player), 0);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
