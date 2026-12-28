/* Sound_StartStreamRamp88: twin of Sound_SetStreamVolume with offset 0x88.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}
 *     add   r0, r0, #0x88
 *     bl    Sound_StartRamp
 *     ldmia sp!, {r3, pc}
 */

extern void Sound_StartRamp(void *obj, int target, unsigned short frames);

void Sound_StartStreamRamp88(char *p, int arg1, unsigned short arg2) {
    if (p == 0) return;
    Sound_StartRamp(p + 0x88, arg1, arg2);
}
