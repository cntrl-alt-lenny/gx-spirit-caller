/* Gs_GetSocketError: returns the value stored at `gGsLastSocketError`.
 * Gs_CheckSocketResult stores the last socket error here.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern int gGsLastSocketError;

int Gs_GetSocketError(int unused0) {
    return gGsLastSocketError;
}
