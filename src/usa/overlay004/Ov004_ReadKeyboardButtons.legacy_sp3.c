#include "ov004_wifi.h"

extern const u8 *gOv004_KeyboardCodes[KEYBOARD_LAYOUTS];
/* What the function keys and the buttons type. */
extern const u8 gOv004_FunctionKeyCodes[KEYBOARD_FUNCTION_KEYS];
extern const u8 gOv004_KeyboardButtonCodes[KEYBOARD_BUTTONS];

/* Works the keyboard with the console's buttons. */
void Ov004_ReadKeyboardButtons(void) {
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveKeyboardCursor(0);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveKeyboardCursor(1);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveKeyboardCursor(2);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveKeyboardCursor(3);
    }
    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        int key = gOv004_Keyboard->selectedKey;

        if (key < KEYBOARD_CHAR_KEYS) {
            if (!gOv004_Keyboard->canType) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            gOv004_Keyboard->typed = gOv004_KeyboardCodes[gOv004_Keyboard->layout][key];
            if (gOv004_Keyboard->layout == KEYBOARD_SHIFTED) {
                Ov004_SetKeyboardLayout(KEYBOARD_PLAIN);
            }
            return;
        } else if (key - KEYBOARD_CHAR_KEYS < KEYBOARD_FUNCTION_KEYS) {
            switch (key - KEYBOARD_CHAR_KEYS) {
            case KEY_CAPS - KEYBOARD_CHAR_KEYS:
                Ov004_ToggleCaps();
                return;
            case KEY_SHIFT - KEYBOARD_CHAR_KEYS:
                Ov004_ToggleShift();
                return;
            case KEY_SPACE - KEYBOARD_CHAR_KEYS:
                if (!gOv004_Keyboard->canType) {
                    Ov004_PlaySound(UI_SOUND_REFUSED);
                    return;
                }
                break;
            case KEY_DELETE - KEYBOARD_CHAR_KEYS:
                if (!gOv004_Keyboard->canDelete) {
                    Ov004_PlaySound(UI_SOUND_REFUSED);
                    return;
                }
                break;
            }
            if (gOv004_Keyboard->layout == KEYBOARD_SHIFTED) {
                Ov004_SetKeyboardLayout(KEYBOARD_PLAIN);
            }
            gOv004_Keyboard->typed = gOv004_FunctionKeyCodes[key - KEYBOARD_CHAR_KEYS];
            return;
        } else {
            gOv004_Keyboard->typed = gOv004_KeyboardButtonCodes[key - KEY_BUTTONS];
        }
    }
    if (Ov004_IsKeyRepeated(UI_KEY_B)) {
        if (!gOv004_Keyboard->canDelete) {
            if (gOv004_Keyboard->refused) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_Keyboard->refused = 1;
            return;
        }
        gOv004_Keyboard->typed = TYPED_DELETE;
    } else if (Ov004_IsKeyReleased(UI_KEY_B)) {
        gOv004_Keyboard->refused = 0;
    }
    if (Ov004_IsKeyPressed(UI_KEY_X)) {
        Ov004_ToggleCaps();
    }
    if (Ov004_IsKeyPressed(UI_KEY_Y)) {
        Ov004_ToggleShift();
    }
}
