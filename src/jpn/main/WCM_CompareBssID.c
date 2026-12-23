/* WCM_CompareBssID: 6-byte equality compare, clean leaf (no frame). Returns 1
 * if first 6 bytes equal, else 0. Early-return-in-loop prevents unrolling;
 * mwcc uses ip(r12) as the index with register-offset ldrb. Signed counter
 * -> blt. No prologue/epilogue -> tier-neutral; default `.c` (2.0/sp1p5). */

int WCM_CompareBssID(const unsigned char *a, const unsigned char *b) {
    int i;
    for (i = 0; i < 6; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}
