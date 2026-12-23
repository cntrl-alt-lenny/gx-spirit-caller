/* func_ov002_02281964: call a helper with a function-pointer literal
 * argument, bail if negative; else take the card of the player's hand
 * at the result and forward its id through a
 * (unsigned short) cast to a second sink. */
#include "../game/ov002_duel.h"

extern void func_ov002_02281910(void);
extern int func_ov002_0228d434(int arg0, void *fn, int a, int b);
extern int func_ov002_0227c588(int arg0, int one, unsigned short field);

int func_ov002_02281964(int arg0) {
    int result;
    Ov002CardWord *slot;
    result = func_ov002_0228d434(arg0, (void *)func_ov002_02281910, 1, 1);
    if (result < 0)
        return 0;
    slot = &data_ov002_022cf08c.players[arg0 & 1].hand[result];
    return func_ov002_0227c588(arg0, 1, (unsigned short)slot->id) == 0;
}
