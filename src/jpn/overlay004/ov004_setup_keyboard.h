#ifndef OV004_SETUP_KEYBOARD_H
#define OV004_SETUP_KEYBOARD_H

/* The keyboard on the touch screen: 47 keys that type a character, four
 * function keys and two buttons. */

#include "ov004_setup_ui.h"

enum {
    KEY_CAPS = 0x2f,
    KEY_SHIFT = 0x30,
    KEY_SPACE = 0x31,
    KEY_DELETE = 0x32,
    KEY_BUTTONS = 0x33
};

#define KEYBOARD_CHAR_KEYS KEY_CAPS
#define KEYBOARD_FUNCTION_KEYS 4
#define KEYBOARD_BUTTONS 2
#define KEYBOARD_ROWS 4
#define KEYBOARD_COLUMNS 12
#define KEYBOARD_LAYOUTS 3
#define KEYBOARD_BUTTON_ROW KEYBOARD_ROWS
#define KEYBOARD_SLIDE_STEP 12      /* pixels a row moves per frame */

enum {
    KEYBOARD_PLAIN,
    KEYBOARD_SHIFTED,
    KEYBOARD_CAPS
};

#define TYPED_DELETE 0x80
#define TYPED_NONE 0xff

typedef struct {
    UiCanvas *canvases[KEYBOARD_LAYOUTS][KEYBOARD_ROWS];
    UiOam *keys[KEYBOARD_CHAR_KEYS];
    UiOam *functionKeys[KEYBOARD_FUNCTION_KEYS];
    UiSprite *buttons[KEYBOARD_BUTTONS];
    UiSprite *rows[KEYBOARD_ROWS];
    UiSprite *cursor;
    UiTask *task;
    u8 typed;
    u8 layout;
    s8 touchedKey;
    s8 litKey;
    s8 previousKey;
    s8 selectedKey;
    u8 heldFrames;
    u8 canDelete;
    u8 canType;
    u8 refused;
} Keyboard;

extern Keyboard *data_ov004_022938bc;

/* Corners of the character keys, function keys and buttons, and their sizes. */
extern const UiPoint data_ov004_02208e0c[KEYBOARD_CHAR_KEYS];
extern const UiPoint data_ov004_02208dec[KEYBOARD_FUNCTION_KEYS];
extern const UiPoint data_ov004_02208de4[KEYBOARD_BUTTONS];
extern const UiPoint data_ov004_02208dc0;
extern const UiPoint data_ov004_02208dfc[KEYBOARD_FUNCTION_KEYS];
extern const UiPoint data_ov004_02208dbc;
/* The function keys' two tables again, from the space key on. */
extern const UiPoint data_ov004_02208df4[2];
extern const UiPoint data_ov004_02208e04[2];

/* Moves the cursor to the key next to it: 0 left, 1 up, 2 right, 3 down. */
extern void func_ov004_021e429c(int direction);
/* Moves a row to `y`: 0 to 3 the characters', 4 the two buttons'. */
extern void func_ov004_021e4964(int layout, int row, int y);
/* Switches to a layout. */
extern void func_ov004_021e48d8(int layout);
/* Caps and shift, on or off. */
extern void func_ov004_021e50cc(void);
extern void func_ov004_021e5094(void);
/* Lights a key, -1 for none. */
extern void func_ov004_021e4e3c(int key);

#endif
