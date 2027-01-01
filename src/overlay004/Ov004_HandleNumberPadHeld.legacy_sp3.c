#include "game/ov004_setup_geometry.h"
#include "ov004_wifi.h"

/* Lights the key under the stylus as long as it is the one first touched, and repeats the delete
 * key. */
void Ov004_HandleNumberPadHeld(void) {
    UiRect rect;
    int i;

    if (Ov004_IsRectHeld(&gOv004_WholeScreen) != 0) {
        for (i = 0; i < NUMPAD_DIGITS; i++) {
            Ov004_MakeRect(&gOv004_NumberPadKeyCorners[i], &gOv004_NumberPadKeySize, &rect);
            if (Ov004_IsRectHeld(&rect) != 0) {
                if (gOv004_NumberPad->touched == i) {
                    Ov004_LightNumberPadKey(i);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < NUMPAD_FUNCTION_KEYS; i++) {
            Ov004_MakeRect(&gOv004_NumberPadSmallKeyCorners[i], &gOv004_NumberPadSmallKeySize,
                           &rect);
            if (Ov004_IsRectHeld(&rect) != 0) {
                if (gOv004_NumberPad->touched == i + NUMPAD_DIGITS) {
                    Ov004_LightNumberPadKey(i + NUMPAD_DIGITS);
                    if (i == NUMPAD_KEY_DELETE - NUMPAD_DIGITS) {
                        gOv004_NumberPad->heldFrames++;
                        if (gOv004_NumberPad->heldFrames >= REPEAT_DELAY) {
                            if (gOv004_NumberPad->canDelete == 0) {
                                Ov004_PlaySound(UI_SOUND_REFUSED);
                                gOv004_NumberPad->touched = -1;
                            } else {
                                gOv004_NumberPad->result = NUMPAD_TYPED_DELETE;
                                gOv004_NumberPad->heldFrames -= REPEAT_INTERVAL;
                            }
                        }
                        return;
                    }
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < NUMPAD_BUTTONS; i++) {
            Ov004_MakeRect(&gOv004_NumberPadButtonCorners[i], &gOv004_NumberPadButtonSize, &rect);
            if (Ov004_IsRectHeld(&rect) != 0) {
                if (gOv004_NumberPad->touched == i + NUMPAD_KEY_BUTTONS) {
                    Ov004_LightNumberPadKey(i + NUMPAD_KEY_BUTTONS);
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
