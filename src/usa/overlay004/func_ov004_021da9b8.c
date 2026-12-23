#include "../game/ov004_core.h"

typedef struct { char pad[0x60]; unsigned short value; } Save;
extern Save data_02104ccc;
typedef struct { char pad[0xd54]; int count; } Counter;
extern Counter data_02103fcc;
/* Thunk to func_ov004_021d37e4, which takes the row and fills the output row. */
extern void func_ov004_021da9ac(int index, unsigned int *out);
/* Its definition leaves the card id in r0 for func_0202b060(id). */
extern unsigned char func_0202b998(int id);
extern int func_020371b8(int a0, int r1, int r2, int r3);
void func_ov004_021da9b8(int index) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    unsigned int out[8];
    func_ov004_021da9ac(index, out);
    if (out[0] >= 0xfa0) {
        if ((int)func_0202b998(out[0]) < 3) {
            data_02104ccc.value = out[0];
            data_02103fcc.count = 3 - func_0202b998(out[0]);
            s->nextScreen = 4;
        } else {
            func_020371b8(0x43, -1, 0, 1);
            return;
        }
    } else {
        s->selectedRow = index;
        s->unk74 = 0;
        s->unk7c = 0;
        s->unk78 = 0;
    }
    func_020371b8(0x3a, -1, 0, 1);
}
