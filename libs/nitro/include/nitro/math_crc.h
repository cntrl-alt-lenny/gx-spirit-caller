/* nitro/math_crc.h: checksums.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_MATH_CRC_H_
#define NITRO_MATH_CRC_H_

#ifdef __cplusplus
extern "C" {
#endif

void MATHi_CRC32InitTableRev(void *table, unsigned int polynomial);
int MATH_CalcCRC32(const void *table, const void *data, int size);
int MATH_CalcCRC16(const void *table, const void *data, int size);

#ifdef __cplusplus
}
#endif

#endif
