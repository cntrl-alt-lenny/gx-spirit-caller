/* Vram_RejectTextureAllocation: const-return — `return 0`.
 *
 *     mov r0, #0x0
 *     bx  lr
 */

int Vram_RejectTextureAllocation(void) { return 0; }
