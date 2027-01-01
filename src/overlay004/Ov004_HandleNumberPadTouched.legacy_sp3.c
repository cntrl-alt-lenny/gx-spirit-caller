#include "game/ov004_setup_geometry.h"
#include "ov004_wifi.h"

void Ov004_HandleNumberPadTouched(void) {
    UiRect rect;
    int i;

    if (Ov004_IsRectTouched(&gOv004_WholeScreen) == 0) {
        return;
    }

    gOv004_NumberPad->touched = -1;
    for (i = 0; i < NUMPAD_DIGITS; i++) {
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

    for (i = 0; i < NUMPAD_FUNCTION_KEYS; i++) {
        Ov004_MakeRect(&gOv004_NumberPadSmallKeyCorners[i], &gOv004_NumberPadSmallKeySize, &rect);
        if (Ov004_IsRectTouched(&rect) != 0) {
            if ((i == NUMPAD_KEY_DELETE - NUMPAD_DIGITS && gOv004_NumberPad->canDelete == 0) ||
                (i == NUMPAD_KEY_ADVANCE - NUMPAD_DIGITS && gOv004_NumberPad->canAdvance == 0)) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            Ov004_PlaySound(UI_SOUND_KEY);
            gOv004_NumberPad->touched = i + NUMPAD_DIGITS;
            return;
        }
    }

    for (i = 0; i < NUMPAD_BUTTONS; i++) {
        Ov004_MakeRect(&gOv004_NumberPadButtonCorners[i], &gOv004_NumberPadButtonSize, &rect);
        if (Ov004_IsRectTouched(&rect) != 0) {
            Ov004_PlaySound(UI_SOUND_KEY);
            gOv004_NumberPad->touched = i + NUMPAD_KEY_BUTTONS;
            return;
        }
    }
}
