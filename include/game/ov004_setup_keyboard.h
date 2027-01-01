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

/* The delete key under the stylus, here and on the number pad: frames until it
 * repeats, and between two repeats. */
#define REPEAT_DELAY 40
#define REPEAT_INTERVAL 7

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

extern Keyboard *gOv004_Keyboard;

/* Corners of the character keys, function keys and buttons, and their sizes. */
extern const UiPoint gOv004_KeyCorners[KEYBOARD_CHAR_KEYS];
extern const UiPoint gOv004_FunctionKeyCorners[KEYBOARD_FUNCTION_KEYS];
extern const UiPoint gOv004_KeyboardButtonCorners[KEYBOARD_BUTTONS];
extern const UiPoint gOv004_KeySize;
extern const UiPoint gOv004_FunctionKeySizes[KEYBOARD_FUNCTION_KEYS];
extern const UiPoint gOv004_KeyboardButtonSize;
/* The function keys' two tables again, from the space key on. */
extern const UiPoint gOv004_SpaceKeyCorner[2];
extern const UiPoint gOv004_SpaceKeySize[2];

/* Moves the cursor to the key next to it; UI_MOVE_... of ov004_cursor_moves.h. */
extern void Ov004_MoveKeyboardCursor(int direction);
/* Moves a row to `y`: 0 to 3 the characters', 4 the two buttons'. */
extern void Ov004_PlaceKeyboardRow(int page, int row, int y);
/* Switches to a layout. */
extern void Ov004_SetKeyboardLayout(int mode);
/* Caps and shift, on or off. */
extern void Ov004_ToggleCaps(void);
extern void Ov004_ToggleShift(void);
/* Lights a key, -1 for none. */
extern void Ov004_LightKey(int a);

#endif
