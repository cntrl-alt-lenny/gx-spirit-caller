#include "../game/sound_load.h"
#include "../game/sound.h"

/* Sound_GetStream: return data + arg * 0xc4. Pointer to slot in
 * a 0xc4-byte stride array.
 *
 *     ldr r2, =data
 *     mov r1, #0xc4
 *     mla r0, r1, r0, r2     ; r0 = arg * 0xc4 + r2
 *     bx  lr
 */

void *Sound_GetStream(int idx) {
    return (char *)gSoundStreamPlayers + idx * 0xc4;
}
