/* func_ov002_021b4254: count the effects of card `id` in the chain of this copy of a card
 * (func_ov002_021b3d2c). */
#include "game/ov002_duel.h"

extern int func_ov002_021b3d2c(int node, int id);

int func_ov002_021b4254(int copy, int id) {
    return func_ov002_021b3d2c(data_ov002_022cf16c.records[copy].unk2, id);
}
