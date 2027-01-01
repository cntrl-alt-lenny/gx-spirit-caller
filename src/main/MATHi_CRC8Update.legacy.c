/* Adds `len` bytes to a CRC-8. */
#include "game/digest_tables.h"

void MATHi_CRC8Update(unsigned char *table, unsigned char *state_ptr, const unsigned char *data,
    unsigned int len) {
    unsigned char s = *state_ptr;
    unsigned int i;

    for (i = 0; i < len; i++) {
        s = table[(unsigned char)(s ^ *data)];
        data++;
    }
    *state_ptr = s;
}
