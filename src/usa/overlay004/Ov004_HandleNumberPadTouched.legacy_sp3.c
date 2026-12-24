#include "ov004_wifi.h"

extern const UiPoint gOv004_NumberPadKeySize;
extern const UiPoint gOv004_NumberPadSmallKeySize;
extern const UiPoint gOv004_NumberPadButtonSize;
extern const UiPoint gOv004_NumberPadSmallKeyCorners[];
extern const UiPoint gOv004_NumberPadButtonCorners[];
extern const UiPoint gOv004_NumberPadKeyCorners[];

void Ov004_HandleNumberPadTouched(void) {
    UiRect rect;
    int i;

    if (Ov004_IsRectTouched(&gOv004_WholeScreen) == 0) {
        return;
    }

    gOv004_NumberPad->touched = -1;
    for (i = 0; i < 10; i++) {
        Ov004_MakeRect(&gOv004_NumberPadKeyCorners[i], &gOv004_NumberPadKeySize, &rect);
        if (Ov004_IsRectTouched(&rect) != 0) {
            if (gOv004_NumberPad->canType == 0) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            Ov004_PlaySound(UI_SOUND_KEY);
            gOv004_NumberPad->touched = i;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        Ov004_MakeRect(&gOv004_NumberPadSmallKeyCorners[i], &gOv004_NumberPadSmallKeySize, &rect);
        if (Ov004_IsRectTouched(&rect) != 0) {
            if ((i == 0 && gOv004_NumberPad->canDelete == 0) ||
                (i == 1 && gOv004_NumberPad->canAdvance == 0)) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            Ov004_PlaySound(UI_SOUND_KEY);
            gOv004_NumberPad->touched = i + 10;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        Ov004_MakeRect(&gOv004_NumberPadButtonCorners[i], &gOv004_NumberPadButtonSize, &rect);
        if (Ov004_IsRectTouched(&rect) != 0) {
            Ov004_PlaySound(UI_SOUND_KEY);
            gOv004_NumberPad->touched = i + 12;
            return;
        }
    }
}
