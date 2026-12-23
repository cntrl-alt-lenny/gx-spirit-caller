#include "ov004_setup_fade.h"

#define TOP_LAYERS 0x01         /* the first background */
#define BOTTOM_LAYERS 0x15      /* the first and third backgrounds, and sprites */

extern void func_ov004_021e92dc(void);

/* Shows both displays and fades them in from white. */
void func_ov004_021e9328(void) {
    func_ov004_021fec44(UI_FADE_FROM_WHITE, 1, TOP_LAYERS, 8);
    func_ov004_021fec44(UI_FADE_FROM_WHITE, 0, BOTTOM_LAYERS, 8);
    func_ov004_021ff890(1, TOP_LAYERS);
    func_ov004_021ff890(0, BOTTOM_LAYERS);
    func_ov004_021e7958(func_ov004_021e92dc);
}
