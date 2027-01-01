#include "game/ov004_cursor_moves.h"
#include "ov004_wifi.h"

/* The D-pad moves the cursor and A presses the key. Disabled keys make the error sound.
 * B requests deletion of an address group. */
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

        if (key < NUMPAD_DIGITS) {
            if (gOv004_NumberPad->canType) {
                gOv004_NumberPad->result = gOv004_NumberPadCodes.values[key];
                return;
            }
            Ov004_PlaySound(UI_SOUND_REFUSED);
            return;
        }
        if (key - NUMPAD_DIGITS < NUMPAD_FUNCTION_KEYS) {
            if ((key - NUMPAD_DIGITS == NUMPAD_KEY_DELETE - NUMPAD_DIGITS &&
                 !gOv004_NumberPad->canDelete) ||
                (key - NUMPAD_DIGITS == NUMPAD_KEY_ADVANCE - NUMPAD_DIGITS &&
                 !gOv004_NumberPad->canAdvance)) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                return;
            }
            gOv004_NumberPad->result = gOv004_NumberPadSmallKeyCodes.values[key - NUMPAD_DIGITS];
            return;
        }
        gOv004_NumberPad->result = gOv004_NumberPadButtonCodes.values[key - NUMPAD_KEY_BUTTONS];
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
        gOv004_NumberPad->result = NUMPAD_TYPED_DELETE;
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_B)) {
        gOv004_NumberPad->deleteHeld = 0;
    }
}
