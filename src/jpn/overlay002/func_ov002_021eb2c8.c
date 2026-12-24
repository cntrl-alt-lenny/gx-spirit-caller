#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short kind : 6;
    unsigned short : 4;
    unsigned char pad[16];
    unsigned int : 9;
    unsigned int side : 1;
    unsigned int slot : 4;
    unsigned int : 18;
} Card021c1e44;

extern int func_ov002_021c1e10(void *a0, int a1, int a2);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotDefense(int a, int b);
int func_ov002_021eb2c8(Card021c1e44 *a0, int a1, int a2) {
    if (a1 == a0->flag0) return 0;
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].active == 0) return 0;
    if (func_ov002_021c1e10(a0, a1, a2) == 0) return 0;
    if (func_ov002_021c1d64(a0, a1, a2) != 0) return 0;
    if ((unsigned short)(a0->kind + 0xfffa) <= 1) {
        if (a1 != a0->side) return 0;
        if (a2 != a0->slot) return 0;
        switch (a0->f0) {
        case 0x12e4: return Ov002_GetSlotAttack(a1, a2) >= 1000;
        case 0x124f: return Ov002_GetSlotDefense(a1, a2) <= 500;
        case 0x1250: return Ov002_GetSlotAttack(a1, a2) <= 500;
        }
    }
    return 0;
}
