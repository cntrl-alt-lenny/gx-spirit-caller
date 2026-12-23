#include "game/ov002_selection.h"

extern int func_ov002_02271ab4(void);

int func_ov002_02273b1c(void) {
    if (data_ov002_022cd300.flag1) {
        data_ov002_022cd300.mode = 0;
        return 1;
    }
    return func_ov002_02271ab4();
}
