/* func_ov002_021b4174: count the effects of card `id` in the chain of this copy of a card
 * (func_ov002_021b3c4c). */
#include "../game/ov002_duel.h"

extern int func_ov002_021b3c4c(int node, int id);

int func_ov002_021b4174(int copy, int id) {
    return func_ov002_021b3c4c(data_ov002_022cf08c.records[copy].unk2, id);
}
