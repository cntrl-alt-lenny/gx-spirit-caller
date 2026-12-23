#include "../game/ov002_duel.h"

extern int func_ov002_021ca43c(int arg0);
extern int func_0202e1e0(int id);

int func_ov002_021ca4dc(int arg0) {
    int flags = func_ov002_021ca43c(arg0);

    if (flags & 1) {
        return 0;
    }
    if (flags & 2) {
        Ov002CardRecord *p = &data_ov002_022cf08c.records[arg0];
        int id = p->id;
        if (func_0202e1e0(id) != 0) {
            return 0;
        }
    }
    if (flags & 4) {
        if ((arg0 & 1) == 0) {
            return 0;
        }
    }
    if (flags & 8) {
        if ((arg0 & 1) == 1) {
            return 0;
        }
    }
    return 1;
}
