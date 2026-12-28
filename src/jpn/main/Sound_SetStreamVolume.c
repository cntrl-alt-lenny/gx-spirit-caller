#include "../game/sound.h"

/* Sound_SetStreamVolume: null-guarded offset call into Sound_StartRamp
 * with arg + 0x94.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     add   r0, r0, #0x94
 *     bl    Sound_StartRamp
 *     ldmia sp!, {r3, pc}
 */

struct SoundRamp;
extern void Sound_StartRamp(struct SoundRamp *obj, int target, int frames);

void Sound_SetStreamVolume(SoundStreamPlayer *p, int arg1, unsigned short arg2) {
    if (p == 0) return;
    Sound_StartRamp(&p->volume, arg1, arg2);
}
