#include "game/ov002_areas.h"

typedef struct {
    unsigned short b;
    unsigned short bit0 : 1;
    unsigned short : 15;
    int zero1, zero2, zero3, zero4, zero5;
} arg_struct_t;

extern unsigned int Ov002_MoveSlotsByEffect(arg_struct_t *s, int mask, int kind, int flags);

unsigned int func_ov002_021de41c(int a, int b, int c) {
    arg_struct_t s = {0};
    s.b = (unsigned short)b;
    s.bit0 = (unsigned short)a;
    return Ov002_MoveSlotsByEffect(&s, c, GRAVE, 2);
}
