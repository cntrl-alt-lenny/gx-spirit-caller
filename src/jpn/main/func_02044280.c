/* func_02044280: byte-scan; return 1 if any of the first 32 bytes is
 * non-zero, else 0. Flat (no stack), signed-int loop counter.
 */

int func_02044280(const unsigned char *buf) {
    int i;
    for (i = 0; i < 32; i++) {
        if (buf[i] != 0) return 1;
    }
    return 0;
}
