#include "game/ov002_duel.h"

struct Bits { u16 side:1; u16 pad:11; u16 mode:2; u16 other:1; u16 top:1; };
struct Self { u16 id; struct Bits bits; u16 pad[4]; u16 result; };
struct Func021f4a00Self;
struct F021f4a4c_Self;
extern int func_ov002_021f4a00(struct Func021f4a00Self *self, int unused1);
extern int func_ov002_021f4a4c(struct F021f4a4c_Self *self, int unused1);
extern int func_ov002_02257594(void *arg0, int arg1);
extern int func_ov002_0227ddf8(struct Self *self);
extern int Ov002_AskYesNo(int x);
extern void Ov002_QueueLoseLifePointsAsCost(int arg0, int arg1);
struct State { char pad[0x5b4]; int phase; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
int func_ov002_021f60fc(struct Self *self, int arg) {
    switch (data_ov002_022ce288.phase) {
    case 0:
        if (self->bits.mode == 0) {
            if (func_ov002_02257594(self, arg) == 2) {
                if (self->id == 0x1517 && arg == 0) {
                    data_ov002_022cf16c.dialogResult = 1;
                } else if (data_ov002_022cd744[self->bits.side] == 1) {
                    data_ov002_022cf16c.dialogResult = func_ov002_0227ddf8(self);
                } else if (self->id == 0x1a1a) {
                    Ov002_AskYesNo(0x2f);
                } else {
                    Ov002_AskYesNo(0x10e);
                }
                data_ov002_022ce288.phase++;
                return 0;
            } else {
                data_ov002_022cf16c.dialogResult = 0;
            }
        } else {
            data_ov002_022cf16c.dialogResult = 1;
        }
        data_ov002_022ce288.phase++;
        return 0;
    case 1:
        self->result = data_ov002_022cf16c.dialogResult;
        if (data_ov002_022cf16c.dialogResult == 0) return 1;
        switch (self->id) {
        case 0x12f3:
        case 0x14c2:
            Ov002_QueueLoseLifePointsAsCost(self->bits.side ^ self->bits.other, 500);
            break;
        case 0x1517:
            Ov002_QueueLoseLifePointsAsCost(self->bits.side ^ self->bits.other, 800);
            break;
        case 0x14de:
            return func_ov002_021f4a00((struct Func021f4a00Self *)self, arg);
        case 0x1624:
            return func_ov002_021f4a4c((struct F021f4a4c_Self *)self, arg);
        }
        return 1;
    }
    return 1;
}
