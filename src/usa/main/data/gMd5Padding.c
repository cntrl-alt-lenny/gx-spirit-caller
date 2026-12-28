/* Reader: CPSi_md5_result.legacy.c: CPSi_md5_calc(a, gMd5Padding, len) -- opaque memcpy source,
 * len<=0x78.
 */

unsigned int gMd5Padding[16] = {
    0x00000080,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
};
