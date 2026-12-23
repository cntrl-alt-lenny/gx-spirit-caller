/* func_ov002_02281a28: if (arg1==11) test whether the id of the
 * player's hand[arg2] resolves (via func_0202b878) to 0x16. */
#include "game/ov002_duel.h"

extern u32 func_0202b878(int id);

int func_ov002_02281a28(int arg0, int arg1, int arg2)
{
    Ov002CardWord *arr;

    if (arg1 == 0xb) {
        arr = data_ov002_022cf16c.players[arg0 & 1].hand;
        if (func_0202b878(arr[arg2].id) == 0x16)
            return 1;
    }
    return 0;
}
