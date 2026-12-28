#include "../game/library_objects.h"

/* Snd_SetChannelPriority: sibling of 02087c94 (different helper).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [r0]; cmp r0, #0
 *     addeq sp, sp, #4; ldmfdeq sp!, {pc}
 *     ldrb r0, [r0, #0x3c]
 *     bl SND_SetPlayerChannelPriority(p->playerNo)
 *     add sp, sp, #4; ldmfd sp!, {pc}
 */
extern void SND_SetPlayerChannelPriority(int x, int b);

void Snd_SetChannelPriority(SndHandle *handle, int arg1) {
    SndSeqPlayer *p = handle->player;
    if (p == 0) return;
    SND_SetPlayerChannelPriority(p->playerNo, arg1);
}
