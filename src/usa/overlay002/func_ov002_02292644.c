#include "../game/ov002_duel.h"

struct Arg {
    unsigned short a;
    unsigned short b : 1;
};

int func_ov002_02292644(struct Arg *arg, int unused1)
{
    int found;

    if (data_ov002_022cf08c.fieldSpell != arg->a) {
        found = 0;
        if (data_ov002_022cf08c.players[arg->b & 1].slots[10].card.id != 0 && data_ov002_022cf08c.players[arg->b & 1].slots[10].active != 0) {
            found = 1;
        }
        return found == 0;
    }
    return 0;
}
