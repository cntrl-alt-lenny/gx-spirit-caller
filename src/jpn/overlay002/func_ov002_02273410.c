/* func_ov002_02273410: if the global's low-byte bitfield is 0, reset it to
 * 0x1e, then tail-call func_ov002_022719c4. */
#include "../game/ov002_selection.h"

extern void func_ov002_022719c4(void);

void func_ov002_02273410(void) {
    if (data_ov002_022cd220.phase == 0) {
        data_ov002_022cd220.phase = 0x1e;
    }
    func_ov002_022719c4();
}
