#include "../game/library_objects.h"

/* Snd_SetHandleTrackPan: sibling of 02087c94 (different helper).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [r0]; cmp r0, #0
 *     addeq sp, sp, #4; ldmfdeq sp!, {pc}
 *     ldrb r0, [r0, #0x3c]
 *     bl Snd_WriteTrackPan(p->playerNo)
 *     add sp, sp, #4; ldmfd sp!, {pc}
 */
extern void Snd_WriteTrackPan(int player, unsigned int trackMask, int value);

void Snd_SetHandleTrackPan(SndHandle *handle, unsigned int arg1, int arg2) {
    SndSeqPlayer *p = handle->player;
    if (p == 0) return;
    Snd_WriteTrackPan(p->playerNo, arg1, arg2);
}
