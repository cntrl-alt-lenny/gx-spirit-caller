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

extern St data_ov002_022cd314;

extern int func_02030538(int id);
extern int func_0202e2a4(int id);

int func_ov002_022044ec(Obj *self) {
    u32 id;

    if (self->kind != 18) {
        return 0;
    }
    if (self->ptr == 0) {
        return 0;
    }
    if (data_ov002_022cd314.side != 1 - self->bit0) {
        return 0;
    }
    id = data_ov002_022cf08c.players[data_ov002_022cd314.side & 1].slots[data_ov002_022cd314.idx].card.id;
    if (id == 0) {
        return 0;
    }
    if (func_02030538(id) == 0 && func_0202e2a4(id) == 0) {
        if (data_ov002_022cf08c.players[data_ov002_022cd314.side & 1].slots[data_ov002_022cd314.idx].card.marked) {
            return 1;
        }
    }
    return 0;
}
