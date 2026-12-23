#include "../game/ov002_duel.h"

extern unsigned int func_0202b854(int id);
extern int func_ov002_021b414c(int arg0, int arg1);
extern int func_ov002_021b9048(int a, int b);
extern int func_ov002_021bd5e8(int arg0);
extern int func_ov002_021b3d48(int arg0, int arg1, int arg2);
int func_ov002_021c37e4(int side, int index) {
    int i;
    int temp;
    int value;
    int id;
    Ov002Player *slot;
    id = data_ov002_022cf08c.records[index].id;
    value = func_0202b854(id);
    if (value == 0) return 0;
    temp = func_ov002_021b414c(index, 0x18d9);
    if (temp > 0) value = temp;
    if (func_ov002_021b9048(id, 3) != 0) {
        i = 0;
        do {
            slot = &data_ov002_022cf08c.players[i & 1];
            if (slot->slots[10].card.id == 0x150b && (slot->slots[10].active & ~((slot->slots[10].flags >> 6) & 1) & ~(((slot->slots[10].flags >> 1) | (slot->slots[10].flags >> 2)) & 1)) != 0) {
                if (func_ov002_021bd5e8(slot->slots[10].card.id) != 0) {
                    value--;
                    if (value < 1) value = 1;
                }
            }
        } while (++i < 2);
    }
    temp = func_ov002_021b3d48(side, 0xb, 0x15c7);
    if (temp != 0) {
        value -= temp * 2;
        if (value < 1) value = 1;
    }
    return value;
}
