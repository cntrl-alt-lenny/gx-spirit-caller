#include "../game/ov002_duel.h"

extern int func_ov002_021b9dec(int player, int slot);
extern int func_0202e274(int unused0);
extern int func_0202ecb0(int id);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02263b7c(int self, int arg) {
    unsigned i;
    for (i = data_ov002_022cf08c.scanIndex; i < 10; i = ++data_ov002_022cf08c.scanIndex) {
        int player;
        unsigned slot = i % 5;
        player = self ^ (i / 5);
        unsigned card;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        Ov002Slot *p = base->slots;
        card = p[slot].card.id;
        int id = func_ov002_021b9dec(player, slot);
        if (func_0202e274(card) && func_0202ecb0(id)) {
            unsigned flags = base->slots[slot].flags;
            unsigned value = base->slots[slot].active;
            value &= ~((flags >> 6) & 1);
            if (value & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                unsigned field;
                unsigned sign;
                Ov002CardWord *w = &p[slot].card;
                unsigned short param;
                sign = player << 31;
                field = slot << 16;
                unsigned packed;
                sign &= 0x80000000;
                sign |= 0xa200000;
                field &= 0x1f0000;
                packed = (unsigned short)id | (sign | field);
                param = w->index * 2 + w->player;
                if (func_ov002_021e2fc4(packed, (unsigned short)param, arg)) {
                    ++data_ov002_022cf08c.scanIndex;
                    return 0;
                }
            }
        }
    }
    return 1;
}
