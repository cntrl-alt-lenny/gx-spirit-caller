/* Sound_Stop: 2-call helper with constant args.
 *
 *     stmdb sp!, {r3, lr}
 *     mov   r0, #0x1
 *     bl    func_02034bd8
 *     mov   r0, #0x0
 *     bl    VBlank_SetSoundCallback
 *     ldmia sp!, {r3, pc}
 */

extern void func_02034bd8(int x);
extern void VBlank_SetSoundCallback(int x);

void Sound_Stop(void) {
    func_02034bd8(1);
    VBlank_SetSoundCallback(0);
}
