#include "ov004_wifi.h"

extern const UiPoint gOv004_NumberPadKeySize;
extern const UiPoint gOv004_NumberPadSmallKeySize;
extern const UiPoint gOv004_NumberPadButtonSize;
extern const UiPoint gOv004_NumberPadSmallKeyCorners[];
extern const UiPoint gOv004_NumberPadButtonCorners[];
extern const UiPoint gOv004_NumberPadKeyCorners[];

void Ov004_HandleNumberPadHeld(void) {
    UiRect rect;
    int i;

    if (Ov004_IsRectHeld(&gOv004_WholeScreen) != 0) {
        for (i = 0; i < 10; i++) {
            Ov004_MakeRect(&gOv004_NumberPadKeyCorners[i], &gOv004_NumberPadKeySize, &rect);
            if (Ov004_IsRectHeld(&rect) != 0) {
                if (gOv004_NumberPad->touched == i) {
                    Ov004_LightNumberPadKey(i);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < 2; i++) {
            Ov004_MakeRect(&gOv004_NumberPadSmallKeyCorners[i], &gOv004_NumberPadSmallKeySize,
                           &rect);
            if (Ov004_IsRectHeld(&rect) != 0) {
                if (gOv004_NumberPad->touched == i + 10) {
                    Ov004_LightNumberPadKey(i + 10);
                    if (i == 0) {
                        gOv004_NumberPad->heldFrames++;
                        if (gOv004_NumberPad->heldFrames >= 40) {
                            if (gOv004_NumberPad->canDelete == 0) {
                                Ov004_PlaySound(UI_SOUND_REFUSED);
                                gOv004_NumberPad->touched = -1;
                            } else {
                                gOv004_NumberPad->typed = 16;
                                gOv004_NumberPad->heldFrames -= 7;
                            }
                        }
                        return;
                    }
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < 2; i++) {
            Ov004_MakeRect(&gOv004_NumberPadButtonCorners[i], &gOv004_NumberPadButtonSize, &rect);
            if (Ov004_IsRectHeld(&rect) != 0) {
                if (gOv004_NumberPad->touched == i + 12) {
                    Ov004_LightNumberPadKey(i + 12);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }
    }

clearSelection:
    Ov004_LightNumberPadKey(-1);
resetHold:
    gOv004_NumberPad->heldFrames = 0;
}
