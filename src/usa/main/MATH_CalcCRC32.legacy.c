#include "../game/digest_tables.h"

int MATH_CalcCRC32(unsigned int *table, const void *data, int size) {
    unsigned int out = -1;
    MATHi_CRC32UpdateRev(table, &out, data, size);
    return ~out;
}
