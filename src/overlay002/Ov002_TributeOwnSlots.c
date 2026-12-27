#include "game/ov002_areas.h"

extern int Ov002_MoveSlotsByEffect(void *self, int mask, int kind, int flags);

struct Ov002SelfArg {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short : 15;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
    unsigned int w4;
    unsigned int w5;
};

int Ov002_TributeOwnSlots(int arg0, int arg1) {
    struct Ov002SelfArg s = {0};
    s.b0 = (unsigned short)arg0;
    return Ov002_MoveSlotsByEffect(&s, arg1, GRAVE, 0x1000);
}
