#include "../game/ov002_duel.h"

struct F02207250_F14 {
    unsigned int idx  : 9;
    unsigned int flag : 1;
    unsigned int pad  : 9;
    unsigned int kind : 4;
    unsigned int rest : 9;
};

struct F02207250_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02207250_Self {
    unsigned short f0;
    struct F02207250_F2 f2;
    unsigned char pad[0x10];
    struct F02207250_F14 f14;
};

extern int Card_IsMonster(int x);

int func_ov002_02207160(struct F02207250_Self *self) {
    if (self->f2.tag6 == 0x16) {
        if (self->f14.flag == self->f2.bit0) {
            return 0;
        }
        if (self->f14.kind != 0xe) {
            return 0;
        }
        return Card_IsMonster(data_ov002_022cf08c.records[self->f14.idx].id) != 0;
    }
    return 0;
}
