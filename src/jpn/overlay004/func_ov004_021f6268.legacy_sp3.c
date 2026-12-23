#include "ov004_wifi.h"

#define BOTTOM_LAYERS 0x15      /* the first and third backgrounds, and sprites */

/* Shows the bottom display and fades it in from white. */
void func_ov004_021f6268(void) {
    func_ov004_021fe9e4(UI_FADE_FROM_WHITE, 0, BOTTOM_LAYERS, 8);
    func_ov004_021ff630(0, BOTTOM_LAYERS);
    func_ov004_021e7744(func_ov004_021f6238);
}
