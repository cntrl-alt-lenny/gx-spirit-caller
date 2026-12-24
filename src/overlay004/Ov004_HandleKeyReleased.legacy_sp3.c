#include "ov004_wifi.h"

extern const u8 gOv004_KeyboardButtonCodes[];
extern const u8 gOv004_FunctionKeyCodes[];
extern const UiPoint gOv004_ShiftKeyCorner;
extern const UiPoint gOv004_ShiftKeySize;
extern const u8 *const gOv004_KeyboardCodes[];

/* Stylus release on the on-screen keyboard. The key under the stylus is pressed only if it is the
 * one first touched. */
void Ov004_HandleKeyReleased(void) {
    UiRect rect;
    const UiPoint *size;
    const UiPoint *pos;
    int i;

    gOv004_Keyboard->typed = 0;
    if (!Ov004_IsRectReleased(&gOv004_WholeScreen)) {
        return;
    }

    for (i = 0; i < 47; i++) {
        Ov004_MakeRect(&gOv004_KeyCorners[i], &gOv004_KeySize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_Keyboard->touchedKey != i) {
                return;
            }
            gOv004_Keyboard->typed = gOv004_KeyboardCodes[gOv004_Keyboard->layout][i];
            if (gOv004_Keyboard->layout == 1) {
                Ov004_SetKeyboardLayout(0);
            }
            gOv004_Keyboard->selectedKey = i;
            Ov004_ShowKeyboardCursor();
            return;
        }
    }

    /* The first two of the four wide keys switch the page and come last. */
    size = gOv004_SpaceKeySize;
    pos = gOv004_SpaceKeyCorner;
    for (i = 2; i < 4; i++, size++, pos++) {
        Ov004_MakeRect(pos, size, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_Keyboard->touchedKey != i + 47) {
                return;
            }
            gOv004_Keyboard->typed = gOv004_FunctionKeyCodes[i];
            if (gOv004_Keyboard->layout == 1) {
                Ov004_SetKeyboardLayout(0);
            }
            gOv004_Keyboard->selectedKey = i + 47;
            Ov004_ShowKeyboardCursor();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        Ov004_MakeRect(&gOv004_KeyboardButtonCorners[i], &gOv004_KeyboardButtonSize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_Keyboard->touchedKey != i + 51) {
                return;
            }
            gOv004_Keyboard->typed = gOv004_KeyboardButtonCodes[i];
            gOv004_Keyboard->selectedKey = i + 51;
            Ov004_ShowKeyboardCursor();
            return;
        }
    }

    Ov004_MakeRect(&gOv004_FunctionKeyCorners[0], &gOv004_FunctionKeySizes[0], &rect);
    if (Ov004_IsRectReleased(&rect)) {
        if (gOv004_Keyboard->touchedKey != 47) {
            return;
        }
        Ov004_ToggleCaps();
        gOv004_Keyboard->selectedKey = 47;
        Ov004_ShowKeyboardCursor();
        return;
    }

    Ov004_MakeRect(&gOv004_ShiftKeyCorner, &gOv004_ShiftKeySize, &rect);
    if (Ov004_IsRectReleased(&rect)) {
        if (gOv004_Keyboard->touchedKey != 48) {
            return;
        }
        Ov004_ToggleShift();
        gOv004_Keyboard->selectedKey = 48;
        Ov004_ShowKeyboardCursor();
    }
}
