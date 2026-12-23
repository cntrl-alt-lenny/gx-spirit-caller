/* func_0200b340: byte-narrowing copy. For i in [0, n), dst[i] = (u8)src[i]
 * where src is a u32 array. Returns 1.
 */

int func_0200b340(unsigned char *dst, const unsigned int *src, unsigned int n) {
    unsigned int i;
    for (i = 0; i < n; i++) {
        dst[i] = (unsigned char)src[i];
    }
    return 1;
}
