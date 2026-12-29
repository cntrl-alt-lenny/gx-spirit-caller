#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

typedef struct {
    unsigned short b;
    unsigned short bit0 : 1;
    unsigned short : 15;
    int zero1, zero2, zero3, zero4, zero5;
} arg_struct_t;

unsigned int Ov002_DestroySlotsByCardId(int player, int cardId, int mask) {
    arg_struct_t s = {0};
    s.b = (unsigned short)cardId;
    s.bit0 = (unsigned short)player;
    return Ov002_MoveSlotsByEffect((Ov002Effect *)&s, mask, GRAVE, 2);
}
