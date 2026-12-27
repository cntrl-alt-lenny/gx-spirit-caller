#include "../game/ov002_duel.h"

int func_ov002_022ae5dc(unsigned short *active) {
    if (*active != 0) {
        if (data_ov002_022cf08c.selectionKind == 1) {
            return 1;
        }
    }
    return 0;
}
