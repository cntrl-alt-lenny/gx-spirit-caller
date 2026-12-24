/* func_ov002_022818c4: accept if the cf098 count exceeds 6, or arg0 lacks
 * Ov002_CountActiveCardsOf(0x1387). */
#include "ov002_core.h"
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);

int func_ov002_022818c4(int arg0) {
    if (*(unsigned int *)((char *)data_ov002_022cf098 + (arg0 & 1) * 0x868) > 6)
        return 1;
    if (Ov002_CountActiveCardsOf(arg0, 0x1387, -1) == 0)
        return 1;
    return 0;
}
