#include "../game/save_io.h"

#include <nitro/math_crc.h>

u32 Save_GetChecksum(const void *data, u32 length) {
    u32 table[256];

    MATHi_CRC32InitTableRev(table, 0xedb88320u);
    return MATH_CalcCRC32(table, data, length);
}
