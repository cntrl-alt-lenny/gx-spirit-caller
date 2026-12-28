/* Gs_GetSocketError: returns the value stored at `gGsLastSocketError`.
 * Gs_CheckSocketResult stores the last socket error here.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word gGsLastSocketError
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern int gGsLastSocketError;

int Gs_GetSocketError(int unused0) {
    return gGsLastSocketError;
}
