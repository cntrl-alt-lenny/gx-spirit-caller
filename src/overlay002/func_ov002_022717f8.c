/* func_ov002_022717f8: gate on arg1+arg2<=4, forward to
 * Ov002_CanTribute, then either a per-player slot check (0x868
 * stride) or a byte-packed table scan over data_ov002_022cd300's
 * u16 array at +0x10, gated by its +8 count byte. */
#include "game/ov002_selection.h"

#include "ov002_core.h"


extern int Ov002_CanTribute(int bit0, int player, int sum);
extern int Ov002_GetSlotCardId(int player, int sum);
extern int Card_IsDestinyHero(int);

int func_ov002_022717f8(int player, int arg1, int arg2) {
    int sum = arg1 + arg2;

    if (sum > 4)
        return 0;

    if (Ov002_CanTribute(data_ov002_022cd300.player, player, sum) == 0)
        return 0;

    if (data_ov002_022cd300.count == 0) {
        if (player != data_ov002_022cd300.player) {
            char *row = data_ov002_022cf1a4 + (player & 1) * 0x868;
            if (*(unsigned short *)(row + sum * 20) == 0)
                return 0;
        }
        if (Card_IsDestinyHero(Ov002_GetSlotCardId(player, sum)) == 0)
            return 0;
    } else {
        unsigned short packed;
        int j;

        for (j = 0; j < data_ov002_022cd300.count; j++) {
            packed = (unsigned char)player | ((unsigned char)sum << 8);
            if (packed == data_ov002_022cd300.list[j])
                return 0;
        }
    }

    return 0x800;
}
