/* Save_HasError: read pointer field at offset 0x4 of `gSaveState`.
 *
 * Sibling of Sleep_IsDisabled (offset 0).
 *
 *     ldr r0, .L_xxxx
 *     ldr r0, [r0, #0x4]
 *     bx  lr
 * .L_xxxx: .word gSaveState
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char gSaveState[];

void *Save_HasError(void) {
    return *(void **)(gSaveState + 0x4);
}
