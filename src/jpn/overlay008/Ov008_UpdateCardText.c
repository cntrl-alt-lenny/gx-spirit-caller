#include "../game/ov008_core.h"

/* One frame of the upper screen while it shows a card. */
void Ov008_UpdateCardText(int nextPage) {
    if (gOv008_InfoPointer->shown == 0) {
        return;
    }
    func_0202cc50(gOv008_InfoPointer->card);
    if (func_0202cda4() != 0 && nextPage != 0) {
        func_0202cdd0();
    }
    func_0202d94c();
}
