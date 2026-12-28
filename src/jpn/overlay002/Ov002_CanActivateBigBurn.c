#include "../game/ov002_duel.h"

struct F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct B2 {
    unsigned short bit0 : 1;
    unsigned short pad : 13;
    unsigned short bit14 : 1;
    unsigned short rest : 1;
};

struct Self {
    unsigned short f0;
    struct F2 f2;
};

struct Other {
    unsigned short f0;
    struct B2 f2;
    unsigned short f4;
    unsigned short cnt : 8;
    unsigned short cnthi : 8;
};

extern int Card_IsMonster(int id);
extern unsigned short Ov002_GetTargetSlot(struct Other *o, int i);
extern int Ov002_GetTargetCopy(struct Other *effect, int index);

int Ov002_CanActivateBigBurn(struct Self *self, struct Other *other) {
    int i;
    if (!other)
        return 0;
    if (1 - self->f2.bit0 != (other->f2.bit0 ^ other->f2.bit14))
        return 0;
    for (i = 0; i < other->cnt; i++) {
        /* The original cuts the returned u16 to 16 bits again; going through a u32 keeps that. */
        unsigned int location = Ov002_GetTargetSlot(other, i);

        if (((((unsigned short)location) >> 8) & 0xff) == 0xe) {
            if (Card_IsMonster(gOv002_Duel.records[Ov002_GetTargetCopy(other, i)].id) != 0)
                return 1;
        }
    }
    return 0;
}
