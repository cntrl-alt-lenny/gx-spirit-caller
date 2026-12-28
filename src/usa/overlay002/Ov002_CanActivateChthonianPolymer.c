#include "../game/ov002_duel.h"

struct F0220b8e8_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F0220b8e8_Self {
    unsigned short f0;
    struct F0220b8e8_F2 f2;
    unsigned char pad4[0x10];
    unsigned int idx : 9;
    unsigned int a : 1;
    unsigned int mid : 7;
    unsigned int flag : 1;
    unsigned int hi : 14;
};

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Card_IsFusion(int id);
extern int Card_AllowsFusionSummon(int id);

int Ov002_CanActivateChthonianPolymer(struct F0220b8e8_Self *self) {
    int id;
    if (Ov002_CountTributableMonstersExcept(self->f2.bit0, -1) == 0) {
        return 0;
    }
    if (self->f2.tag6 == 8) {
        id = gOv002_Duel.records[self->idx].id;
        if (self->a != 1 - self->f2.bit0) {
            return 0;
        }
        if (Card_IsFusion(id) == 0) {
            return 0;
        }
        if (Card_AllowsFusionSummon(id) == 0) {
            return 0;
        }
        return self->flag != 0;
    }
    return 0;
}
