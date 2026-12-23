/* Orig shape (32 B, 6 ARM insns + 2 pool words):
 *
 *     push  {r3, lr}
 *     ldr   r0, [pc, #12]             ; r0 = &data_ov010_021b8be4 (pool reloc)
 *     bl    NNS_G2dInitImageProxy             ; helper1(&data_ov010_021b8be4)
 *     ldr   r0, [pc, #8]              ; r0 = &data_ov010_021b8bd0
 *     bl    NNS_G2dInitImagePaletteProxy             ; helper2(&data_ov010_021b8bd0)
 *     pop   {r3, pc}
 *     .word data_ov010_021b8be4
 *     .word data_ov010_021b8bd0
 *
 * Two helpers each taking an external data-symbol pointer (BSS data). mwcc pool-loads the addresses +
 * emits sequential calls. `helper1(data1); helper2(data2);`.
 */

extern int NNS_G2dInitImageProxy(void *arg);
extern int NNS_G2dInitImagePaletteProxy(void *arg);
extern char data_ov010_021b8be4[];
extern char data_ov010_021b8bd0[];

void func_ov010_021b2af8(void) {
    NNS_G2dInitImageProxy(data_ov010_021b8be4);
    NNS_G2dInitImagePaletteProxy(data_ov010_021b8bd0);
}
