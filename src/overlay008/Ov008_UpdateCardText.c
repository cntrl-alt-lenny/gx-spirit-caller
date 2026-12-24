#include "game/ov008_core.h"

/* One frame of the upper screen while it shows a card. */
void Ov008_UpdateCardText(int nextPage) {
    if (gOv008_InfoPointer->shown == 0) {
        return;
    }
    func_0202cca4(gOv008_InfoPointer->card);
    if (func_0202cdf8() != 0 && nextPage != 0) {
        func_0202ce24();
    }
    func_0202d9a0();
}
