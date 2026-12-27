/* Ov002_CanActivateReturnSoul: global-check + helper-tail. */
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateWithListableCard(void *effect, int arg);

int Ov002_CanActivateReturnSoul(void *self, int arg) {
    if (data_ov002_022cf08c.phase != 5) return 0;
    return Ov002_CanActivateWithListableCard(self, arg);
}
