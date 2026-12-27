#include "game/ov002_duel.h"

int func_ov002_022ae718(unsigned short *active) {
    if (*active != 0) {
        if (data_ov002_022cf16c.selectionKind == 1) {
            return 1;
        }
    }
    return 0;
}
