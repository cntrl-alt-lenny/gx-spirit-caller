#include "../game/ov009_core.h"

extern u32 gDisplayCardScript[];                 /* the script that shows the card */

/* Shows the card with its text on the upper screen, or goes back to the digits. */
int Ov009_SetDisplayCardShown(Display *display, int shown) {
    Script *script;

    display->cardShown = shown;
    script = display->script;
    if (shown != 0) {
        if (script == 0) {
            display->script = Script_Open(gDisplayCardScript);
            Script_Start(display->script);
            Ov009_SetDisplayCard(display, display->card, 1);
        }
        Script_SetPath(PATH_CARD, display->path);
        CardText_Init(1, 2);
    } else {
        if (script != 0) {
            Script_Close(script);
            display->script = 0;
        }
    }
    CardText_SetVisible(display->cardShown);
    return 1;
}
