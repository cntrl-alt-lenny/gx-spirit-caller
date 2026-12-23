#include "ov004_wifi.h"

#define REG_KEYINPUT (*(volatile u16 *)0x04000130)
#define SHARED_KEYS (*(volatile u16 *)0x027fffa8)   /* X, Y and the lid, from the other processor */
#define KEY_MASK 0x2fff
#define KEYS 14
#define REPEAT_START 40
#define REPEAT_NEXT 47

extern u8 data_ov004_02293c98[KEYS];    /* frames each key has been held */

/* Reads the keys: held, just pressed, just released, and pressed or repeating.
 * A held key repeats after 40 frames, then every 7. */
void func_ov004_021fff3c(void) {
    InputWork *work = data_ov004_02293c94;
    u16 keys = ((REG_KEYINPUT | SHARED_KEYS) ^ KEY_MASK) & KEY_MASK;
    int i;

    work->keyDown = keys & (work->keyHeld ^ keys);
    data_ov004_02293c94->keyUp = work->keyHeld & (work->keyHeld ^ keys);
    data_ov004_02293c94->keyHeld = keys;
    data_ov004_02293c94->keyRepeat = data_ov004_02293c94->keyDown;
    for (i = 0; i < KEYS; i++) {
        u16 key = 1 << i;

        if (!(keys & key)) {
            data_ov004_02293c98[i] = 0;
            continue;
        }
        data_ov004_02293c98[i]++;
        if (data_ov004_02293c98[i] == REPEAT_START) {
            data_ov004_02293c94->keyRepeat |= key;
        } else if (data_ov004_02293c98[i] == REPEAT_NEXT) {
            data_ov004_02293c94->keyRepeat |= key;
            data_ov004_02293c98[i] = REPEAT_START;
        }
    }
}
