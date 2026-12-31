/* Sound_SetPauseState: conditional + unconditional byte stores.
 *
 *     ldrb r3, [r0, #0x71]
 *     cmp  r3, #0x0
 *     strneb r2, [r0, #0x71]    ; if (b_71 != 0) b_71 = c
 *     strb r1, [r0, #0x70]       ; b_70 = b (always)
 *     bx   lr
 */

#include "../game/sound_playback.h"
#include "../game/sound_state.h"

void Sound_SetPauseState(SoundEntry *p, unsigned char b, unsigned char c) {
    if (p->nextPauseState != 0) {
        p->nextPauseState = c;
    }
    p->pauseState = b;
}
