/* Gs_GetSocketError: returns the value stored at `data_0219e3f0`.
 * Gs_CheckSocketResult stores the last socket error here.
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern int data_0219e3f0;

int Gs_GetSocketError(int unused0) {
    return data_0219e3f0;
}
