/* func_ov002_021b1c68: index (>=1) of the first of the duel's nodes, from
 * nodes[1] on, whose kind is 0. */
#include "../game/ov002_duel.h"

int func_ov002_021b1c68(int unused0) {
    int count = 1;
    if (data_ov002_022cf08c.nodes[1].kind == 0) {
        return 1;
    }
    do {
        ++count;
    } while (data_ov002_022cf08c.nodes[count].kind != 0);
    return count;
}
