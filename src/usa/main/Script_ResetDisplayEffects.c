/* Reset brightness, window enables and blend control on both screens.
 * Leave the OBJ-window outside mask and blend coefficients in place. */
#include "../game/script_views.h"
#include <nitro/gx.h>

typedef struct {
    unsigned short first : 6;
    unsigned short pad : 2;
    unsigned short second : 6;
} WindowMasks;

typedef struct {
    unsigned int displayControl;
    char pad4[0x44];
    WindowMasks inside;
    WindowMasks outside;
    char pad4c[4];
    unsigned short blend;
} MainDisplay;

typedef struct {
    WindowMasks inside;
    WindowMasks outside;
    char pad4[4];
    unsigned short blend;
} SubWindows;

int Script_ResetDisplayEffects(void) {
    MainDisplay *main;
    SubWindows *sub;

    GXx_SetMasterBrightness_((unsigned short *)0x0400006c, 0);
    GXx_SetMasterBrightness_((unsigned short *)0x0400106c, 0);
    main = (MainDisplay *)0x4000000;
    main->displayControl &= ~0xe000;
    *(unsigned int *)0x4001000 &= ~0xe000;
    sub = (SubWindows *)0x4001048;
    main->inside.first = 0x20;
    main->inside.second = 0x20;
    main->outside.first = 0x20;
    sub->inside.first = 0x20;
    sub->inside.second = 0x20;
    sub->outside.first = 0x20;
    main->blend = 0;
    sub->blend = 0;
    return 1;
}
