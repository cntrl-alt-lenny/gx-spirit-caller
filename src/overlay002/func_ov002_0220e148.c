/* func_ov002_0220e148: global-check + helper-tail. */
#include "game/ov002_duel.h"

extern int func_ov002_021ff500(void *self, int arg);

int func_ov002_0220e148(void *self, int arg) {
    if (data_ov002_022cf16c.phase != 5) return 0;
    return func_ov002_021ff500(self, arg);
}
