/* Dwc_AllocMemory: identical shape to Dwc_FreeMemory — blx-thunk
 * through function pointer gDwcAllocFunc. 8 insns. sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     ldr   r3, .L_020454c8
 *     ldr   r3, [r3, #0x0]
 *     blx   r3
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 *  .L_020454c8: .word gDwcAllocFunc
 */

extern void *(*gDwcAllocFunc)(int, int, int);

void *Dwc_AllocMemory(int allocationKind, int size, int alignment) {
    return gDwcAllocFunc(allocationKind, size, alignment);
}
