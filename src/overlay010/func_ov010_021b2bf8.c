/* func_ov010_021b2bf8: C-42 — two-call thunk with pool-loaded data-pointer args.
 *
 * Orig shape (32 B, 6 ARM insns + 2 pool words):
 *
 *     push  {r3, lr}
 *     ldr   r0, [pc, #12]             ; r0 = &data_ov010_021b8ce4 (pool reloc)
 *     bl    NNS_G2dInitImageProxy             ; helper1(&data_ov010_021b8ce4)
 *     ldr   r0, [pc, #8]              ; r0 = &data_ov010_021b8cd0
 *     bl    NNS_G2dInitImagePaletteProxy             ; helper2(&data_ov010_021b8cd0)
 *     pop   {r3, pc}
 *     .word data_ov010_021b8ce4
 *     .word data_ov010_021b8cd0
 *
 * Brief 237 C-42 — two helpers each taking an external data-symbol
 * pointer (BSS data). mwcc pool-loads the addresses + emits sequential
 * calls. Natural recipe: `helper1(data1); helper2(data2);`.
 *
 * See `func_ov002_021b0c34.c` for the recipe rationale.
 */

extern int NNS_G2dInitImageProxy(void *arg);
extern int NNS_G2dInitImagePaletteProxy(void *arg);
extern char data_ov010_021b8ce4[];
extern char data_ov010_021b8cd0[];

void func_ov010_021b2bf8(void) {
    NNS_G2dInitImageProxy(data_ov010_021b8ce4);
    NNS_G2dInitImagePaletteProxy(data_ov010_021b8cd0);
}
