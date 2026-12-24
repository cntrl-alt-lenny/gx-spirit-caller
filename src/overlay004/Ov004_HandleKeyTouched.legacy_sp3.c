#include "ov004_wifi.h"

extern const int gOv004_FunctionKeySounds[];

/* Stylus press on the on-screen keyboard. Remembers which key was touched first, or -1; keys that
 * are switched off only make the error sound. */
void Ov004_HandleKeyTouched(void) {
    UiRect rect;
    int i;

    if (!Ov004_IsRectTouched(&gOv004_WholeScreen)) {
        return;
    }
    gOv004_Keyboard->touchedKey = -1;

    for (i = 0; i < 47; i++) {
        Ov004_MakeRect(&gOv004_KeyCorners[i], &gOv004_KeySize, &rect);
        if (Ov004_IsRectTouched(&rect)) {
            if (!gOv004_Keyboard->canType) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            Ov004_PlaySound(UI_SOUND_KEY);
            gOv004_Keyboard->touchedKey = i;
            return;
        }
    }

    for (i = 0; i < 4; i++) {
        Ov004_MakeRect(&gOv004_FunctionKeyCorners[i], &gOv004_FunctionKeySizes[i], &rect);
        if (Ov004_IsRectTouched(&rect)) {
            if ((i == 3 && !gOv004_Keyboard->canDelete) || (i == 2 && !gOv004_Keyboard->canType)) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            Ov004_PlaySound(gOv004_FunctionKeySounds[i]);
            gOv004_Keyboard->touchedKey = i + 47;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        Ov004_MakeRect(&gOv004_KeyboardButtonCorners[i], &gOv004_KeyboardButtonSize, &rect);
        if (Ov004_IsRectTouched(&rect)) {
            Ov004_PlaySound(UI_SOUND_KEY);
            gOv004_Keyboard->touchedKey = i + 51;
            return;
        }
    }
}
