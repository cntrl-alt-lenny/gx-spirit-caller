/* func_ov002_0226d86c: RMW data_ov002_022cd220's packed int (bit0=player,
 * mask 0xff8000ff, bits8+ = arg1), set a flag bit at +0x16, zero byte +8;
 * gate on Ov002_CountTributableMonstersExcept(player,-1) >= func_ov002_0226d724(arg1);
 * else forward to func_ov002_021b1120(&func_ov002_02271708). */
#include "../game/ov002_selection.h"

extern int Ov002_CountTributableMonstersExcept(int bit0, int mask);
extern int func_ov002_0226d724(int id);
extern int func_ov002_021b1120(int (*fn)(int, int, int));
extern int func_ov002_02271708(int, int, int);

int func_ov002_0226d86c(int player, int arg1) {
    Ov002Selection *g = &data_ov002_022cd220;

    g->player = player;
    g->card = arg1;
    g->flag1 = 1;
    g->count = 0;

    {
        int r1 = Ov002_CountTributableMonstersExcept(player, 0 - 1);
        int r2 = func_ov002_0226d724(arg1);
        if (r1 < r2)
            return 0;
    }
    return func_ov002_021b1120(func_ov002_02271708) != 0;
}
