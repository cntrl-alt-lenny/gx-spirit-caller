#include "ov004_wifi.h"

extern const u8 gOv004_NumberPadButtonCodes[];
extern const u8 gOv004_NumberPadSmallKeyCodes[];
extern const UiPoint gOv004_NumberPadKeySize;
extern const UiPoint gOv004_NumberPadSmallKeySize;
extern const UiPoint gOv004_NumberPadButtonSize;
extern const UiPoint gOv004_NumberPadSmallKeyCorners[];
extern const UiPoint gOv004_NumberPadButtonCorners[];
extern const u8 gOv004_NumberPadCodes[];
extern const UiPoint gOv004_NumberPadKeyCorners[];

/* Stylus release on the on-screen number pad. The key under the stylus is pressed only if it is the
 * one first touched. */
void Ov004_HandleNumberPadReleased(void) {
    UiRect rect;
    int i;

    gOv004_NumberPad->typed = 0;
    if (!Ov004_IsRectReleased(&gOv004_WholeScreen)) {
        return;
    }

    for (i = 0; i < 10; i++) {
        Ov004_MakeRect(&gOv004_NumberPadKeyCorners[i], &gOv004_NumberPadKeySize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_NumberPad->touched != i) {
                return;
            }
            gOv004_NumberPad->typed = gOv004_NumberPadCodes[i];
            gOv004_NumberPad->cursor = i;
            Ov004_ShowNumberPadCursor();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        Ov004_MakeRect(&gOv004_NumberPadSmallKeyCorners[i], &gOv004_NumberPadSmallKeySize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_NumberPad->touched != i + 10) {
                return;
            }
            gOv004_NumberPad->typed = gOv004_NumberPadSmallKeyCodes[i];
            gOv004_NumberPad->cursor = i + 10;
            Ov004_ShowNumberPadCursor();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        Ov004_MakeRect(&gOv004_NumberPadButtonCorners[i], &gOv004_NumberPadButtonSize, &rect);
        if (Ov004_IsRectReleased(&rect)) {
            if (gOv004_NumberPad->touched != i + 12) {
                return;
            }
            gOv004_NumberPad->typed = gOv004_NumberPadButtonCodes[i];
            gOv004_NumberPad->cursor = i + 12;
            Ov004_ShowNumberPadCursor();
            return;
        }
    }
}
