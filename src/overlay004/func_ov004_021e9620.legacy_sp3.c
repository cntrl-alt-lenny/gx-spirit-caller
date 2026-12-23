#include "ov004_setup_fade.h"

#define BOTTOM_LAYERS 0x15      /* the first and third backgrounds, and sprites */

extern void func_ov004_021e95e8(void);

/* Shows the bottom display and fades it in from white. */
void func_ov004_021e9620(void) {
    func_ov004_021fec44(UI_FADE_FROM_WHITE, 0, BOTTOM_LAYERS, 8);
    func_ov004_021ff890(0, BOTTOM_LAYERS);
    func_ov004_021e7958(func_ov004_021e95e8);
}
