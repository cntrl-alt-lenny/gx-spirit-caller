#include "ov002_core.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_CountHandExceptSource(void *self, int b0);

struct Ov002PackedSelf {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short fivebit : 5;
    unsigned short _pad : 6;
    unsigned short twobit : 2;
    unsigned short _pad2 : 2;
};

int Ov002_CanActivateDarkDeal(struct Ov002PackedSelf *self, struct Ov002PackedSelf *other) {
    if (other == 0) {
        return 0;
    }
    if (other->fivebit > 10) {
        return 0;
    }
    if (other->twobit != 0) {
        return 0;
    }
    if (other->b0 == self->b0) {
        return 0;
    }
    if (Card_GetType(other->f0) != 0x16) {
        return 0;
    }
    if (Card_GetIcon(other->f0) != 0) {
        return 0;
    }
    return Ov002_CountHandExceptSource(self, self->b0) != 0;
}
