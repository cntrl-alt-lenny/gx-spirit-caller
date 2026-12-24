/* func_ov002_02281884: 1 if query (u16)arg1 holds (Ov002_CountInHand) or the
 * fallback Ov002_CountSlotMatches does. */
#include "ov002_core.h"
extern int Ov002_CountInHand(int player, int b);
extern int Ov002_CountSlotMatches(int player, int b);
int func_ov002_02281884(int player, int arg1) {
    if (Ov002_CountInHand(player, (u16)arg1) != 0) return 1;
    return Ov002_CountSlotMatches(player, arg1) != 0;
}
