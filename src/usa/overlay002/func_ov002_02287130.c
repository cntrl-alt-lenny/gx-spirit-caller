#include "../game/ov002_duel.h"

struct Ov002Arg {
    unsigned short f0;
    unsigned short bit : 1;
    unsigned short rest : 15;
};

extern int func_ov002_021bad9c(unsigned int a, int b, int c);

int func_ov002_02287130(struct Ov002Arg *p)
{
    if (func_ov002_021bad9c(p->bit, 0x1539, -1) != 0) {
        if (data_ov002_022cf08c.turnPlayer != p->bit) {
            if (data_ov002_022cf08c.phase == 5) {
                return 1;
            }
        }
        if (data_ov002_022cf08c.turnPlayer == p->bit) {
            if (data_ov002_022cf08c.phase <= 1) {
                return 1;
            }
        }
    }
    return 0;
}
