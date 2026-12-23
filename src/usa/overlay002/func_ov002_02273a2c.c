#include "../game/ov002_selection.h"

extern int func_ov002_022719c4(void);

int func_ov002_02273a2c(void) {
    if (data_ov002_022cd220.flag1) {
        data_ov002_022cd220.mode = 0;
        return 1;
    }
    return func_ov002_022719c4();
}
