#include "../game/ov002_duel.h"

int Ov002_IsKind1SelectionActive(unsigned short *active) {
    if (*active != 0) {
        if (gOv002_Duel.selectionKind == 1) {
            return 1;
        }
    }
    return 0;
}
