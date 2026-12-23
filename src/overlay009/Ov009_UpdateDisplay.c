#include "game/ov009_core.h"

/* While a card is shown, the Y button turns the page of its text. */
int Ov009_UpdateDisplay(Display *display) {
    if (display->cardShown != 0) {
        func_0202cca4(display->card);
        if (func_0202cdf8() != 0) {
            if (data_02104bac.pressed & KEY_Y) {
                func_0202ce24();
            }
        }
        func_0202d9a0();
    }
    return 1;
}
