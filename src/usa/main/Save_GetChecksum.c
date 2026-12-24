/* Save_GetChecksum: allocate a 0x400-byte stack scratch (CRC32 table), init it
 * with MATHi_CRC32InitTableRev(buf, 0xedb88320) (the reversed CRC-32 polynomial), then
 * compute via MATH_CalcCRC32(buf, arg0, arg1) and return its result.
 */
#include <nitro/math_crc.h>

int Save_GetChecksum(void *a, void *b) {
    char buf[0x400];
    MATHi_CRC32InitTableRev(buf, 0xedb88320u);
    return MATH_CalcCRC32(buf, a, b);
}
