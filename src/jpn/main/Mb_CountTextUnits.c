/* Mb_CountTextUnits: halfword strlen. Shared epilogue (single `mov r0, r2;
 * bx lr` at tail; `beq` skips the loop to land there).
 */

int Mb_CountTextUnits(const unsigned short *s) {
    unsigned short c = *s++;
    int n = 0;
    if (c != 0) {
        do {
            c = *s++;
            n++;
        } while (c != 0);
    }
    return n;
}
