/* Ov002_CanActivateKingOfTheSwamp: extract the 9-bit field (bits 6..14) of arg0[4], query it
 * via Ov002_GoesToGrave, and return the boolean. */
#include "ov002_core.h"
extern int Ov002_GoesToGrave(int a);
int Ov002_CanActivateKingOfTheSwamp(void *arg0) {
    return Ov002_GoesToGrave((unsigned)(*(u16 *)((char *)arg0 + 4) << 17) >> 23) != 0;
}
