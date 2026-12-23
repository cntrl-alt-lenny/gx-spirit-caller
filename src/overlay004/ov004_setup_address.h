#ifndef OV004_SETUP_ADDRESS_H
#define OV004_SETUP_ADDRESS_H

/* The screen with one connection's settings: a list of items that scrolls, and
 * the buttons above and below it. */

#include "ov004_setup_ui.h"

#define ADDRESS_ROW_HEIGHT 29
#define ADDRESS_ROWS 4
#define ADDRESS_SCROLL_END (5 * ADDRESS_ROW_HEIGHT)

enum {
    ADDRESS_ITEM_AUTO_ADDRESS = 2,      /* yes, and no as the next item */
    ADDRESS_ITEM_AUTO_DNS = 7,
    ADDRESS_ITEM_LAST = 10,
    ADDRESS_ITEM_TOP_BUTTON = 11,
    ADDRESS_ITEM_LEFT_BUTTON = 12,
    ADDRESS_ITEM_RIGHT_BUTTON = 13,
    ADDRESS_ITEM_NONE = 14
};

/* Directions of the cursor. */
enum {
    UI_LEFT,
    UI_UP,
    UI_RIGHT,
    UI_DOWN
};

typedef struct {
    void *background;
    u8 addressChoiceLit;
    u8 addressOtherLit;
    u8 dnsChoiceLit;
    u8 dnsOtherLit;
    u16 *map;
    void *tiles;
    void *palette;
    UiCanvas *canvas;
    UiOam *rows[5];
    UiOam *choices[2];
    UiSprite *frame;
    UiTask *scrollTask;
    void *title;
    u8 outcome;
    u8 blink;
    u8 lastButton;
    u8 choice;
    u8 scrollStep;
    u8 closing;
    u8 closeStep;
    u8 refused;
} AddressScreen;

extern AddressScreen *data_ov004_02293bd4;
extern u8 data_ov004_02293bc4;      /* item the cursor stands on */
extern u8 data_ov004_02293bcc;      /* its row on the screen */
extern u16 data_ov004_02293bd0;     /* pixels scrolled */

/* Tasks that scroll by one row, down and up. */
extern void func_ov004_021f09d8(UiTask *task, int arg);
extern void func_ov004_021f0a84(UiTask *task, int arg);

extern void func_ov004_021f0410(int direction);

#endif
