#include "game/ov004_setup_geometry.h"
#include "ov004_wifi.h"

/* Stylus release on the on-screen number pad. The key under the stylus is pressed only if it is the
 * one first touched. */
void Ov004_HandleNumberPadReleased(void) {
    UiRect rect;
    int i;

    gOv004_NumberPad->result = 0;
    if (!Ov004_IsRectReleased(&gOv004_WholeScreen)) {
        return;
    }

    for (i = 0; i < NUMPAD_DIGITS; i++) {
        Ov004_MakeRect(&gOv004_NumberPadKeyCorners[i], &gOv004_NumberPadKeySize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_NumberPad->touched != i) {
                return;
            }
            gOv004_NumberPad->result = gOv004_NumberPadCodes.values[i];
            gOv004_NumberPad->cursor = i;
            Ov004_ShowNumberPadCursor();
            return;
        }
    }

    for (i = 0; i < NUMPAD_FUNCTION_KEYS; i++) {
        Ov004_MakeRect(&gOv004_NumberPadSmallKeyCorners[i], &gOv004_NumberPadSmallKeySize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_NumberPad->touched != i + NUMPAD_DIGITS) {
                return;
            }
            gOv004_NumberPad->result = gOv004_NumberPadSmallKeyCodes.values[i];
            gOv004_NumberPad->cursor = i + NUMPAD_DIGITS;
            Ov004_ShowNumberPadCursor();
            return;
        }
    }

    for (i = 0; i < NUMPAD_BUTTONS; i++) {
        Ov004_MakeRect(&gOv004_NumberPadButtonCorners[i], &gOv004_NumberPadButtonSize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_NumberPad->touched != i + NUMPAD_KEY_BUTTONS) {
                return;
            }
            gOv004_NumberPad->result = gOv004_NumberPadButtonCodes.values[i];
            gOv004_NumberPad->cursor = i + NUMPAD_KEY_BUTTONS;
            Ov004_ShowNumberPadCursor();
            return;
        }
    }
}
