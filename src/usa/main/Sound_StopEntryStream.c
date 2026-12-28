/* Sound_StopEntryStream: deref + null-guarded tail call.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, [r0, #0x0]
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     bl    Sound_StopStream
 *     ldmia sp!, {r3, pc}
 */

struct SoundStreamPlayer;
extern void Sound_StopStream(struct SoundStreamPlayer *player, unsigned short fadeFrames);

void Sound_StopEntryStream(void **p, unsigned short fadeFrames) {
    void *t = *p;
    if (t == 0) return;
    Sound_StopStream(t, fadeFrames);
}
