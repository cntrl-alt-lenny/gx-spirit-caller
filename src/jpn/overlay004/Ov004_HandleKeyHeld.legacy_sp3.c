#include "ov004_wifi.h"

#define REPEAT_DELAY 40
#define REPEAT_INTERVAL 7

/* Lights the key under the stylus as long as it is the one first touched, and
  * repeats the delete key. The code has each of the two endings once and jumps
 * to them from all three loops. Endings written out in the loops, or loops in
 * an inline function that returns which ending applies, give other code, so
 * the gotos stay. */
void Ov004_HandleKeyHeld(void) {
    UiRect rect;
    int i;
    const UiPoint *size;
    const UiPoint *corner;

    if (Ov004_IsRectHeld(&gOv004_WholeScreen)) {
        for (i = 0; i < KEYBOARD_CHAR_KEYS; i++) {
            Ov004_MakeRect(&gOv004_KeyCorners[i], &gOv004_KeySize, &rect);
            if (Ov004_IsRectHeld(&rect)) {
                if (gOv004_Keyboard->touchedKey != i) {
                    goto none;
                }
                Ov004_LightKey(i);
                goto released;
            }
        }
        size = gOv004_SpaceKeySize;
        corner = gOv004_SpaceKeyCorner;
        for (i = KEY_SPACE - KEY_CAPS; i < KEYBOARD_FUNCTION_KEYS; i++, size++, corner++) {
            Ov004_MakeRect(corner, size, &rect);
            if (Ov004_IsRectHeld(&rect)) {
                if (gOv004_Keyboard->touchedKey != i + KEY_CAPS) {
                    goto none;
                }
                Ov004_LightKey(i + KEY_CAPS);
                if (i != KEY_DELETE - KEY_CAPS) {
                    return;
                }
                gOv004_Keyboard->heldFrames++;
                if (gOv004_Keyboard->heldFrames < REPEAT_DELAY) {
                    return;
                }
                if (!gOv004_Keyboard->canDelete) {
                    Ov004_PlaySound(UI_SOUND_REFUSED);
                    gOv004_Keyboard->touchedKey = -1;
                    return;
                }
                gOv004_Keyboard->typed = TYPED_DELETE;
                gOv004_Keyboard->heldFrames -= REPEAT_INTERVAL;
                return;
            }
        }
        for (i = 0; i < KEYBOARD_BUTTONS; i++) {
            Ov004_MakeRect(&gOv004_KeyboardButtonCorners[i], &gOv004_KeyboardButtonSize, &rect);
            if (Ov004_IsRectHeld(&rect)) {
                if (gOv004_Keyboard->touchedKey != i + KEY_BUTTONS) {
                    goto none;
                }
                Ov004_LightKey(i + KEY_BUTTONS);
                goto released;
            }
        }
    }
none:
    Ov004_LightKey(-1);
released:
    gOv004_Keyboard->heldFrames = 0;
}
