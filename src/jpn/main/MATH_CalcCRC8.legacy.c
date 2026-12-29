#include "../game/digest_tables.h"

int MATH_CalcCRC8(unsigned char *table, const void *data, int size) {
    unsigned char out = 0;
    MATHi_CRC8Update(table, &out, data, size);
    return out;
}
