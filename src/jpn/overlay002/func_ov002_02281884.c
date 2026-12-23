/* func_ov002_02281884: 1 if query (u16)arg1 holds (func_ov002_021c3a04) or the
 * fallback func_ov002_021bbc34 does. */
#include "ov002_core.h"
extern int func_ov002_021c3a04(int player, int b);
extern int func_ov002_021bbc34(int player, int b);
int func_ov002_02281884(int player, int arg1) {
    if (func_ov002_021c3a04(player, (u16)arg1) != 0) return 1;
    return func_ov002_021bbc34(player, arg1) != 0;
}
