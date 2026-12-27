#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 side : 1;
    u16 pad2 : 5;
    u16 kind : 6;
    u16 pad3 : 4;
    u32 pad[4];
    void *ptr;
} S;

extern u32 gOv002_Battle;

extern int Ov002_CountMonsters(int side);
extern int Ov002_CountFittingSlots(S *effect);

int Ov002_CanActivateSupercharge(S *p) {
    if (p->kind != 0x12)
        return 0;
    if (p->ptr == 0)
        return 0;
    if (gOv002_Battle != 1 - p->side)
        return 0;
    if (data_ov002_022cf08c.players[p->side & 1].deckCount < 2)
        return 0;
    if (Ov002_CountMonsters(p->side) != 0) {
        int a = Ov002_CountMonsters(p->side);
        if (a == Ov002_CountFittingSlots(p))
            return 2;
    }
    return 0;
}
