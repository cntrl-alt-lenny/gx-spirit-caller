#include "../game/ov002_duel.h"

struct S022068c4 {
    u16 f0;
    u16 bit0 : 1;
    u16 pad : 5;
    u16 type : 6;
    u16 rest : 4;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 idx : 9;
    u32 b9 : 1;
    u32 p1 : 4;
    u32 b14 : 1;
    u32 p2 : 4;
    u32 kind : 4;
    u32 rest2 : 9;
};

extern int Card_IsMonster(int id);

int Ov002_CanActivateShinatoKingOfAHigherPlane(struct S022068c4 *self) {
    if (self->type == 0x16) {
        if (self->b9 == self->bit0) return 0;
        if (!self->b14) return 0;
        if (self->kind != 0xe) return 0;
        return Card_IsMonster(data_ov002_022cf08c.records[self->idx].id) != 0;
    }
    return 0;
}
