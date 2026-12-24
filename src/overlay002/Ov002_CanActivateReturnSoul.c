/* Ov002_CanActivateReturnSoul: global-check + helper-tail. */
#include "game/ov002_duel.h"

extern int func_ov002_021ff500(void *self, int arg);

int Ov002_CanActivateReturnSoul(void *self, int arg) {
    if (data_ov002_022cf16c.phase != 5) return 0;
    return func_ov002_021ff500(self, arg);
}
