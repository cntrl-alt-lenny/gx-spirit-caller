/* Link_FreeMemory: NULL-check wrapper around Memory_FreeBlock.
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldmeqia sp!, {r3, pc}         ; null → early return (void)
 *     bl    Memory_FreeBlock
 *     ldmia sp!, {r3, pc}
 *
 * 5 ARM instructions, 0x14 bytes. The conditional `ldmeqia` is mwcc's
 * standard early-return codegen for a top-of-function null-guard
 * followed by an unconditional delegated call. Contrast with a
 * symmetric `if (x) Memory_FreeBlock(x); return;` form, which emits the
 * exact same bytes — both parse to this idiom.
 */

extern void Memory_FreeBlock(void *block);

void Link_FreeMemory(void *p) {
    if (p == 0) return;
    Memory_FreeBlock(p);
}
