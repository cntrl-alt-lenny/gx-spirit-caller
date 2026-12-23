#include "../game/ov009_core.h"

/* While a card is shown, the Y button turns the page of its text. */
int Ov009_UpdateDisplay(Display *display) {
    if (display->cardShown != 0) {
        func_0202cc50(display->card);
        if (func_0202cda4() != 0) {
            if (data_02104acc.pressed & KEY_Y) {
                func_0202cdd0();
            }
        }
        func_0202d94c();
    }
    return 1;
}
