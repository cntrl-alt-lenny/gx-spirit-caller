/* Dwc_ResizeBlock: 5-arg call with constant 5th arg (0x20) on
 * stack. sp3 signature (sub sp + 1-step pop).
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     mov   ip, #0x20
 *     str   ip, [sp, #0x0]
 *     bl    Dwc_ResizeAlignedBlock
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 */

extern void *Dwc_ResizeAlignedBlock(int heap, void *p, int size, int d, int align);

void *Dwc_ResizeBlock(int heap, void *p, int size, int d) {
    return Dwc_ResizeAlignedBlock(heap, p, size, d, 0x20);
}
