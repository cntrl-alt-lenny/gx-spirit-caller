/* Gs_GetSocketError: returns the value stored at `data_0219e4d0`.
 * Gs_CheckSocketResult stores the last socket error here.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word data_0219e4d0
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern int data_0219e4d0;

int Gs_GetSocketError(int unused0) {
    return data_0219e4d0;
}
