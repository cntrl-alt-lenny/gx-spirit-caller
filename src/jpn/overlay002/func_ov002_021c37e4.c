#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021b414c(int arg0, int arg1);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_IsFieldSpell(int arg0);
extern int func_ov002_021b3d48(int arg0, int arg1, int arg2);
int func_ov002_021c37e4(int side, int index) {
    int i;
    int temp;
    int value;
    int id;
    Ov002Player *slot;
    id = data_ov002_022cf08c.records[index].id;
    value = Card_GetLevel(id);
    if (value == 0) return 0;
    temp = func_ov002_021b414c(index, 0x18d9);
    if (temp > 0) value = temp;
    if (Ov002_CardHasAttribute(id, 3) != 0) {
        i = 0;
        do {
            slot = &data_ov002_022cf08c.players[i & 1];
            if (slot->slots[10].card.id == 0x150b && (slot->slots[10].active & ~((slot->slots[10].flags >> 6) & 1) & ~(((slot->slots[10].flags >> 1) | (slot->slots[10].flags >> 2)) & 1)) != 0) {
                if (Ov002_IsFieldSpell(slot->slots[10].card.id) != 0) {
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
