#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct S {
    u16 f_0;
    u16 bit0 : 1;
    u16 mid : 5;
    u16 kind : 6;
    u16 rest : 4;
};

struct D1 {
    int pad[0x16e];
    int state;
};

extern struct D1 data_ov002_022ce1a8;

extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_AddListTarget(struct S *self, int arg1, int arg2, int arg3);

int Ov002_ChooseOpponentPicksOwnGraveOnEventFive(struct S *self) {
    if (self->kind == 5) {
        switch (data_ov002_022ce1a8.state) {
        case 0:
            Ov002_RequestCardListChoice(1 - self->bit0, self->f_0, 0);
            data_ov002_022ce1a8.state++;
            return 0;
        case 1:
            Ov002_AddListTarget(self, self->bit0, GRAVE, data_ov002_022cf08c.replyValues[1]);
            return 1;
        }
    }
    return 1;
}
