#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_GetSlotCardId(int a0, int a1);
extern void func_ov002_021e349c(int arg0, int arg1);
extern int func_ov002_021fd72c(unsigned int packed, unsigned short value, int extra);
extern void func_ov002_0226afa4(int arg0, int arg1);

int func_ov002_0226795c(int player, int card) {
    if (data_ov002_022cf08c.scanIndex == 0) {
        data_ov002_022cf08c.scanIndex = 5;
        while (data_ov002_022cf08c.scanIndex < 10) {
            unsigned slot = data_ov002_022cf08c.scanIndex;
            if (Ov002_IsCardActiveAt(player, slot, card)) {
                Ov002CardWord *f = &data_ov002_022cf08c.players[player & 1].slots[slot].card;
                if (func_ov002_021fd72c(((unsigned)(player << 31) & 0x80000000) | 0x4200000 | ((slot << 16) & 0x1f0000) | (unsigned short)card, (unsigned short)(f->index * 2 + f->player), 0)) {
                    func_ov002_0226afa4(player, card);
                    return 0;
                }
            }
            data_ov002_022cf08c.scanIndex++;
        }
    } else if (data_ov002_022cf08c.replyValues[0]) {
        unsigned slot = data_ov002_022cf08c.scanIndex;
        Ov002CardWord *f = &data_ov002_022cf08c.players[player & 1].slots[slot].card;
        int id = Ov002_GetSlotCardId(player, slot);
        unsigned packed = ((unsigned)(player << 31) & 0x80000000) | 0x4200000 | ((slot << 16) & 0x1f0000);
        packed |= (unsigned short)id;
        func_ov002_021e349c(packed, (unsigned short)(f->index * 2 + f->player));
        data_ov002_022cf08c.scanIndex = 0;
        return 0;
    }
    return 1;
}
