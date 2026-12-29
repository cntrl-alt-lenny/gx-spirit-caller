#include "../game/ov004_cursor_moves.h"
#include "ov004_wifi.h"

/* Button input for the on-screen number pad. The D-pad moves the cursor, A presses the key under it
 * (keys that are switched off only make the error sound) and B deletes the last character. */
void Ov004_ReadNumberPadButtons(void) {
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveNumberPadCursor(UI_MOVE_LEFT);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveNumberPadCursor(UI_MOVE_UP);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveNumberPadCursor(UI_MOVE_RIGHT);
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveNumberPadCursor(UI_MOVE_DOWN);
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        int key = gOv004_NumberPad->cursor;

        if (key < 10) {
            if (gOv004_NumberPad->canType) {
                gOv004_NumberPad->typed = gOv004_NumberPadCodes.values[key];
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
            gOv004_NumberPad->typed = gOv004_NumberPadSmallKeyCodes.values[key - 10];
            return;
        }
        gOv004_NumberPad->typed = gOv004_NumberPadButtonCodes.values[key - 12];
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
