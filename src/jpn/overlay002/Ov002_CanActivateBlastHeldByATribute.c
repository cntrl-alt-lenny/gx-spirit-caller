#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 bit0 : 1;
    u16 idx : 5;
    u16 kind : 6;
    u16 pad : 4;
    int pad1[4];
    void *ptr;
} Obj;

typedef struct {
    int side;
    int pad[6];
    int idx;
} St;

extern St gOv002_Battle;

extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToken(int id);

int Ov002_CanActivateBlastHeldByATribute(Obj *self) {
    u32 id;

    if (self->kind != 18) {
        return 0;
    }
    if (self->ptr == 0) {
        return 0;
    }
    if (gOv002_Battle.side != 1 - self->bit0) {
        return 0;
    }
    id = data_ov002_022cf08c.players[gOv002_Battle.side & 1].slots[gOv002_Battle.idx].card.id;
    if (id == 0) {
        return 0;
    }
    if (Card_IsSpecialSummonOnly(id) == 0 && Card_IsToken(id) == 0) {
        if (data_ov002_022cf08c.players[gOv002_Battle.side & 1].slots[gOv002_Battle.idx].card.marked) {
            return 1;
        }
    }
    return 0;
}
