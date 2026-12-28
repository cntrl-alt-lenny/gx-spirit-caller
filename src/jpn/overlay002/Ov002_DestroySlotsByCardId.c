#include "../game/ov002_chain.h"

typedef struct {
    unsigned short b;
    unsigned short bit0 : 1;
    unsigned short : 15;
    int zero1, zero2, zero3, zero4, zero5;
} arg_struct_t;

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

unsigned int Ov002_DestroySlotsByCardId(int a, int b, int c) {
    arg_struct_t s = {0};
    s.b = (unsigned short)b;
    s.bit0 = (unsigned short)a;
    return Ov002_MoveSlotsByEffect((Ov002Effect *)&s, c, GRAVE, 2);
}
