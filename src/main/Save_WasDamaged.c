/* Save_WasDamaged: read pointer field at offset 0x8 of `gSaveState`.
 *
 * Sibling of Sleep_IsDisabled (offset 0). Brief 017 cluster propagation +
 * literal-substitution exception (offset = 0x8).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0x8]
 *     bx  lr
 * .L_xxxx: .word gSaveState
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char gSaveState[];

void *Save_WasDamaged(void) {
    return *(void **)(gSaveState + 0x8);
}
