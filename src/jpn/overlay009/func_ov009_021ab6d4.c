#include "../game/ov009_core.h"

extern u32 data_020f8960[];                 /* the script that shows the card */

/* Shows the card with its text on the upper screen, or goes back to the digits. */
int func_ov009_021ab6d4(Display *display, int shown) {
    Script *script;

    display->cardShown = shown;
    script = display->script;
    if (shown != 0) {
        if (script == 0) {
            display->script = func_02021174(data_020f8960);
            func_02021428(display->script);
            Ov009_SetDisplayCard(display, display->card, 1);
        }
        func_02022228(PATH_CARD, (int)display->path);
        func_0202c8f4(1, 2);
    } else {
        if (script != 0) {
            func_02021278(script);
            display->script = 0;
        }
    }
    func_0202c96c(display->cardShown);
    return 1;
}
