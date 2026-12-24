#include "ov004_wifi.h"

#define KEY_MASK 0x2fff
#define KEYS 14
#define REPEAT_START 40
#define REPEAT_NEXT 47

extern u8 gOv004_KeyFrames[KEYS];    /* frames each key has been held */

/* A key that is held repeats after 40 frames, then every 7. */
void Ov004_ReadKeys(void) {
    InputWork *input = gOv004_Input;
    u16 keys = ((REG_KEYINPUT | *(volatile u16 *)&SHARED_KEYS) ^ KEY_MASK) & KEY_MASK;
    int i;

    input->keyDown = keys & (input->keyHeld ^ keys);
    gOv004_Input->keyUp = input->keyHeld & (input->keyHeld ^ keys);
    gOv004_Input->keyHeld = keys;
    gOv004_Input->keyRepeat = gOv004_Input->keyDown;
    for (i = 0; i < KEYS; i++) {
        u16 key = 1 << i;

        if (!(keys & key)) {
            gOv004_KeyFrames[i] = 0;
            continue;
        }
        gOv004_KeyFrames[i]++;
        if (gOv004_KeyFrames[i] == REPEAT_START) {
            gOv004_Input->keyRepeat |= key;
        } else if (gOv004_KeyFrames[i] == REPEAT_NEXT) {
            gOv004_Input->keyRepeat |= key;
            gOv004_KeyFrames[i] = REPEAT_START;
        }
    }
}
