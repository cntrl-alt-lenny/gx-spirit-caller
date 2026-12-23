/* func_ov002_021b9a40: search records[1..0xff] for id==arg0; if found and
 * known is set, return TRUE. */
#include "../game/ov002_duel.h"

int func_ov002_021b9a40(int id) {
    int i;
    Ov002CardRecord *e = &data_ov002_022cf08c.records[1];
    for (i = 1; i < 0x100; i++, e++) {
        if (e->id == id) {
            if (e->known) return 1;
        }
    }
    return 0;
}
