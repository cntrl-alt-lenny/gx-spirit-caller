/* func_ov002_0228d95c: read active and card.id of the slot (player,idx). If
 * active is nonzero and id==0x118a, return 3. Guard func_0202e2f8(id)!=0
 * -> 2. Else return func_ov002_0227d400(id)!=0. */
#include "game/ov002_duel.h"

extern int func_0202e2f8(int id);
extern int func_ov002_0227d400(int id);

int func_ov002_0228d95c(int player, int idx) {
    Ov002CardWord *slot = &data_ov002_022cf16c.players[player & 1].slots[idx].card;
    unsigned int id = slot->id;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].active != 0) {
        if (id == 0x118a)
            return 3;
    }
    if (func_0202e2f8(id) != 0)
        return 2;
    return func_ov002_0227d400(id) != 0;
}
