#include "../game/ov002_duel.h"

typedef struct {
    unsigned short flag : 1;
    unsigned short rest : 15;
} Hdr;

extern int func_ov002_021c1d64(void *a0, int a1, int a2);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotOpposingFaceUpLevelFour(void *a0, int a1, int a2) {
    unsigned int cnt = data_ov002_022cf08c.players[a1 & 1].slots[a2].card.id;

    if (a2 >= 5) {
        return 0;
    }
    if (cnt == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(a0, a1, a2) != 0) {
        return 0;
    }
    if (a1 != 1 - ((Hdr *)((char *)a0 + 2))->flag) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].active == 0) {
        return 0;
    }
    return Ov002_GetSlotLevel(a1, a2) == 4;
}
