#include "../game/digest_tables.h"

int MATH_CalcCRC16(void *table, void *data, int length) {
    unsigned short out = 0;

    MATHi_CRC16UpdateRev(table, &out, data, length);
    return out;
}
