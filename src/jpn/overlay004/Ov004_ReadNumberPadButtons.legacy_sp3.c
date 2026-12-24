#include "ov004_wifi.h"

extern const u8 gOv004_NumberPadButtonCodes[];
extern const u8 gOv004_NumberPadSmallKeyCodes[];
extern const u8 gOv004_NumberPadCodes[];

/* Button input for the on-screen number pad. The D-pad moves the cursor, A presses the key under it
 * (keys that are switched off only make the error sound) and B deletes the last character. */
void Ov004_ReadNumberPadButtons(void) {
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveNumberPadCursor(0);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveNumberPadCursor(1);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveNumberPadCursor(2);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveNumberPadCursor(3);
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        int key = gOv004_NumberPad->cursor;

        if (key < 10) {
            if (gOv004_NumberPad->canType) {
                gOv004_NumberPad->typed = gOv004_NumberPadCodes[key];
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            return;
        }
        if (key - 10 < 2) {
            if ((key - 10 == 0 && !gOv004_NumberPad->canDelete) ||
                (key - 10 == 1 && !gOv004_NumberPad->canAdvance)) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            gOv004_NumberPad->typed = gOv004_NumberPadSmallKeyCodes[key - 10];
            return;
        }
        gOv004_NumberPad->typed = gOv004_NumberPadButtonCodes[key - 12];
    }

    if (Ov004_IsKeyRepeated(UI_KEY_B)) {
        if (!gOv004_NumberPad->canDelete) {
            if (gOv004_NumberPad->deleteHeld) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_NumberPad->deleteHeld = 1;
            return;
        }
        gOv004_NumberPad->typed = 0x10;
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_B)) {
        gOv004_NumberPad->deleteHeld = 0;
    }
}
