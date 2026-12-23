#include "game/ov009_core.h"

extern u32 data_020f8a40[];                 /* the script that shows the card */

/* Shows the card with its text on the upper screen, or goes back to the digits. */
int func_ov009_021ab7b4(Display *display, int shown) {
    Script *script;

    display->cardShown = shown;
    script = display->script;
    if (shown != 0) {
        if (script == 0) {
            display->script = func_020211c8(data_020f8a40);
            func_0202147c(display->script);
            Ov009_SetDisplayCard(display, display->card, 1);
        }
        func_0202227c(PATH_CARD, (int)display->path);
        func_0202c948(1, 2);
    } else {
        if (script != 0) {
            func_020212cc(script);
            display->script = 0;
        }
    }
    func_0202c9c0(display->cardShown);
    return 1;
}
