#include "game/ov002_duel.h"

typedef struct {
    unsigned short flag : 1;
    unsigned short rest : 15;
} Hdr;

extern int Ov002_IsTrapMonster(int a0, int a1);
extern int func_ov002_021c1ef0(void *a0, int a1, int a2);
extern int func_ov002_021c2084(void *a0, int a1, int a2, int a3);

int func_ov002_021ebe88(void *a0, int a1, int a2) {
    if (a1 == ((Hdr *)((char *)a0 + 2))->flag) {
        return 0;
    }
    if (a2 < 5) {
        if (Ov002_IsTrapMonster(a1, a2) == 0) {
            return 0;
        }
    }
    if (data_ov002_022cf16c.players[a1 & 1].slots[a2].card.id == 0) {
        return 0;
    }
    if (func_ov002_021c1ef0(a0, a1, a2) == 0) {
        return 0;
    }
    return func_ov002_021c2084(a0, a1, a2, 1) != 0;
}
