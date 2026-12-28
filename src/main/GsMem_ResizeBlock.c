/* GsMem_ResizeBlock: 4-arg tail-call thunk into Dwc_ResizeBlock.
 *
 *     ldr ip, .L_020453e4
 *     mov r2, r1
 *     mov r1, r0
 *     mov r3, r2
 *     mov r0, #0x5
 *     bx  ip
 *  .L_020453e4: .word Dwc_ResizeBlock
 */

extern void *Dwc_ResizeBlock(int allocationKind, void *p, int oldSize, int newSize);

void *GsMem_ResizeBlock(void *p, int size) {
    return Dwc_ResizeBlock(5, p, size, size);
}
