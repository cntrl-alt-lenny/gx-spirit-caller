#ifndef OV004_SETUP_ADDRESS_H
#define OV004_SETUP_ADDRESS_H

/* The screen with one connection's settings: a list of items that scrolls, and
 * the buttons above and below it. */

#include "ov004_setup_ui.h"

#define SLOT_ROW_HEIGHT 29
#define SLOT_ROWS 4
#define SLOT_SCROLL_END (5 * SLOT_ROW_HEIGHT)

/* The lines of the list. */
enum {
    SLOT_LINE_NAME,
    SLOT_LINE_KEY,
    SLOT_LINE_AUTO_ADDRESS,
    SLOT_LINE_ADDRESS,
    SLOT_LINE_SUBNET_MASK,
    SLOT_LINE_GATEWAY,
    SLOT_LINE_AUTO_DNS,
    SLOT_LINE_DNS1,
    SLOT_LINE_DNS2
};

/* What the cursor can stand on. */
enum {
    SLOT_ITEM_NAME = 0,
    SLOT_ITEM_KEY = 1,
    SLOT_ITEM_AUTO_ADDRESS = 2,      /* yes, and no as the next item */
    SLOT_ITEM_ADDRESS = 4,
    SLOT_ITEM_SUBNET_MASK = 5,
    SLOT_ITEM_GATEWAY = 6,
    SLOT_ITEM_AUTO_DNS = 7,
    SLOT_ITEM_DNS1 = 9,
    SLOT_ITEM_LAST = 10,             /* the second DNS server */
    SLOT_ITEM_TOP_BUTTON = 11,
    SLOT_ITEM_LEFT_BUTTON = 12,
    SLOT_ITEM_RIGHT_BUTTON = 13,
    SLOT_ITEM_NONE = 14
};

/* Directions of the cursor. */
enum {
    UI_LEFT,
    UI_UP,
    UI_RIGHT,
    UI_DOWN
};

typedef struct {
    UiTask *task;
    u8 litTimers[4];        /* frames that yes and no of the two choices stay lit */
    u16 *map;
    void *palettes[2];
    UiCanvas *canvas;
    UiOam *frames[7];       /* five rows, then the two choices */
    UiOam *logo;
    UiTask *scrollTask;
    UiTask *listTask;
    u8 outcome;
    u8 dragDelay;
    u8 lastButton;
    u8 autoDns;             /* the choice, kept while the address is not automatic */
    u8 scrolled;
    u8 dragging;
    u8 atEnd;
    u8 refused;
} SlotSettings;

extern SlotSettings *gOv004_SlotSettings;
extern u8 gOv004_SlotSettingsItem;      /* item the cursor stands on */
extern u8 gOv004_SlotSettingsRow;      /* its row on the screen */
extern u16 gOv004_SlotSettingsScroll;     /* pixels scrolled */

/* Tasks that scroll by one row, down and up. */
extern void Ov004_SlideSlotSettingsDown(UiTask *task, void *arg);
extern void Ov004_SlideSlotSettingsUp(UiTask *task, void *arg);

extern void Ov004_MoveSlotSettingsCursor(int direction);

#endif
