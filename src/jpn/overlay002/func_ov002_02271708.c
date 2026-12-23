/* func_ov002_02271708: gate on arg1+arg2<=4, forward to
 * func_ov002_021bc7e8, then either a per-player slot check (0x868
 * stride) or a byte-packed table scan over data_ov002_022cd220's
 * u16 array at +0x10, gated by its +8 count byte. */
#include "../game/ov002_selection.h"

#include "ov002_core.h"


extern int func_ov002_021bc7e8(int bit0, int player, int sum);
extern int func_ov002_021b9dec(int player, int sum);
extern int func_0202ed3c(void);

int func_ov002_02271708(int player, int arg1, int arg2) {
    int sum = arg1 + arg2;

    if (sum > 4)
        return 0;

    if (func_ov002_021bc7e8(data_ov002_022cd220.player, player, sum) == 0)
        return 0;

    if (data_ov002_022cd220.count == 0) {
        if (player != data_ov002_022cd220.player) {
            char *row = data_ov002_022cf0c4 + (player & 1) * 0x868;
            if (*(unsigned short *)(row + sum * 20) == 0)
                return 0;
        }

        func_ov002_021b9dec(player, sum);
        if (func_0202ed3c() == 0)
            return 0;
    } else {
        unsigned short packed;
        int j;

        for (j = 0; j < data_ov002_022cd220.count; j++) {
            packed = (unsigned char)player | ((unsigned char)sum << 8);
            if (packed == data_ov002_022cd220.list[j])
                return 0;
        }
    }

    return 0x800;
}
