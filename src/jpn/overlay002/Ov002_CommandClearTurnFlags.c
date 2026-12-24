#include "../game/ov002_duel.h"

typedef struct Misc {
    unsigned short flags;
    char pad[0x80a];
    int f80c;
} Misc;

extern Misc data_ov002_022ce870;

extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern void func_ov002_021b2718(void);

void Ov002_CommandClearTurnFlags(void) {
    int p;
    int i;

    func_ov002_0229acd0(0x48, (data_ov002_022ce870.flags & 0x8000) ? 1 : 0, 0, 0);
    for (p = 0; p < 2; p++) {
        for (i = 0; i <= 11; i++) {
            data_ov002_022cf08c.players[p & 1].slots[i].flags = (unsigned short)data_ov002_022cf08c.players[p & 1].slots[i].flags;
        }
    }
    data_ov002_022cf08c.flags = (unsigned short)data_ov002_022cf08c.flags;
    for (p = 0; p < 2; p++) {
        for (i = 0; i < data_ov002_022cf08c.players[p & 1].graveCount; i++) {
            data_ov002_022cf08c.players[p & 1].grave[i].unk20 = 1;
        }
        for (i = 0; i < data_ov002_022cf08c.players[p & 1].removedCount; i++) {
            data_ov002_022cf08c.players[p & 1].removed[i].unk20 = 1;
        }
    }
    func_ov002_021b2718();
    data_ov002_022ce870.f80c = 0;
}
