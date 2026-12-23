/* func_ov002_02281994: 1 if query (u16)arg1 holds (func_ov002_021c3ae4) or the
 * fallback func_ov002_021bbd14 does. */
#include "ov002_core.h"
extern int func_ov002_021c3ae4(int player, int b);
extern int func_ov002_021bbd14(int player, int b);
int func_ov002_02281994(int player, int arg1) {
    if (func_ov002_021c3ae4(player, (u16)arg1) != 0) return 1;
    return func_ov002_021bbd14(player, arg1) != 0;
}
