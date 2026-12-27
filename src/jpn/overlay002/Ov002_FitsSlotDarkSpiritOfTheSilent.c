#include "../game/ov002_duel.h"

typedef struct {
    unsigned short flag : 1;
    unsigned short rest : 15;
} Hdr;

typedef struct {
    int a;
    char pad[0x18];
    int b;
} Sel;

extern int func_ov002_021c1e10(void *card, int side, int slot);

extern Sel gOv002_Battle;

int Ov002_FitsSlotDarkSpiritOfTheSilent(void *a0, int a1, int a2) {

    if (a2 >= 5) {
        return 0;
    }
    if (a1 == ((Hdr *)((char *)a0 + 2))->flag) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].active == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].card.id == 0) {
        return 0;
    }
    if (func_ov002_021c1e10(a0, a1, a2) == 0) {
        return 0;
    }
    if (gOv002_Battle.a == a1 && gOv002_Battle.b == a2) {
        return 0;
    }
    return 1;
}
