/* NNS_SndPlayerSetTrackPitch: sibling of 02087c94 (different helper).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [r0]; cmp r0, #0
 *     addeq sp, sp, #4; ldmfdeq sp!, {pc}
 *     ldrb r0, [r0, #0x3c]
 *     bl func_02095180(p[60])
 *     add sp, sp, #4; ldmfd sp!, {pc}
 */
extern void func_02095180(int player, unsigned int trackMask, int pitch);

void NNS_SndPlayerSetTrackPitch(void **handle, unsigned int trackMask, int pitch) {
    unsigned char *p = *handle;
    if (p == 0) return;
    func_02095180(p[60], trackMask, pitch);
}
