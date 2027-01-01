/* Reset brightness, window enables and blend control on both screens.
 * Leave the OBJ-window outside mask and blend coefficients in place. */
#include "game/hw_registers.h"
#include "game/script_views.h"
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

    GXx_SetMasterBrightness_((unsigned short *)&REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_((unsigned short *)&REG_DB_MASTER_BRIGHT, 0);
    main = (MainDisplay *)REG_ADDR_DISPCNT;
    main->displayControl &= ~0xe000;
    REG_DB_DISPCNT &= ~0xe000;
    sub = (SubWindows *)REG_ADDR_DB_WININ;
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
