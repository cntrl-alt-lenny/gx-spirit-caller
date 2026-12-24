#include "game/ov002_duel.h"

struct Bits { u16 side:1; u16 pad:11; u16 mode:2; u16 other:1; u16 top:1; };
struct Self { u16 id; struct Bits bits; u16 pad[2]; u16 result; };
struct State { char pad[0x5b4]; int phase; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
extern int func_ov002_02203290(struct Self *self, int arg);
extern int Ov002_AskYesNo(int x);
extern void func_ov002_0226ae30(unsigned int bit, unsigned int one, unsigned int z, unsigned int one2);

int Ov002_StartTypeZeroMagicCrusher(struct Self *self, int arg) {
    switch (data_ov002_022ce288.phase) {
    case 0:
        if (self->bits.mode == 3) {
            data_ov002_022cf16c.dialogResult = 1;
        } else if (func_ov002_02203290(self, arg) == 2) {
            if (data_ov002_022cd744[self->bits.side] == 1) {
                data_ov002_022cf16c.dialogResult = 0;
            } else {
                Ov002_AskYesNo(0x10e);
            }
        } else {
            data_ov002_022cf16c.dialogResult = 0;
        }
        data_ov002_022ce288.phase++;
        return 0;
    case 1:
        self->result = data_ov002_022cf16c.dialogResult;
        if (data_ov002_022cf16c.dialogResult == 0) return 1;
        func_ov002_0226ae30(self->bits.side, 1, 0, 1);
        return 1;
    }
    return 0;
}
