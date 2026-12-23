#include "ov004_wifi.h"

#define TOP_LAYERS 0x01         /* the first background */
#define BOTTOM_LAYERS 0x15      /* the first and third backgrounds, and sprites */

/* Shows both displays and fades them in from white. */
void func_ov004_021f6638(void) {
    func_ov004_021fe9e4(UI_FADE_FROM_WHITE, 1, TOP_LAYERS, 8);
    func_ov004_021fe9e4(UI_FADE_FROM_WHITE, 0, BOTTOM_LAYERS, 8);
    func_ov004_021ff630(1, TOP_LAYERS);
    func_ov004_021ff630(0, BOTTOM_LAYERS);
    func_ov004_021e7744(func_ov004_021f65ec);
}
