/* func_ov002_02273500: if the global's low-byte bitfield is 0, reset it to
 * 0x1e, then tail-call func_ov002_02271ab4. */
#include "game/ov002_selection.h"

extern int func_ov002_02271ab4(void);

int func_ov002_02273500(void) {
    if (data_ov002_022cd300.phase == 0) {
        data_ov002_022cd300.phase = 0x1e;
    }
    return func_ov002_02271ab4();
}
