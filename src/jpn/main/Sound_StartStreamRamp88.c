#include "../game/sound.h"

/* Sound_StartStreamRamp88: twin of Sound_SetStreamVolume with offset 0x88.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     add   r0, r0, #0x88
 *     bl    Sound_StartRamp
 *     ldmia sp!, {r3, pc}
 */

struct SoundRamp;
extern void Sound_StartRamp(struct SoundRamp *obj, int target, int frames);

void Sound_StartStreamRamp88(SoundStreamPlayer *p, int arg1, int arg2) {
    if (p == 0) return;
    Sound_StartRamp(&p->fade, arg1, arg2);
}
