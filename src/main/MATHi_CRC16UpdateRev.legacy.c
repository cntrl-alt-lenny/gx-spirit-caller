/* Adds `len` bytes to a CRC-16 that runs from the lowest bit. */
#include "game/digest_tables.h"

void MATHi_CRC16UpdateRev(unsigned short *table, unsigned short *state_ptr, unsigned char *data,
    unsigned int len) {
    unsigned int s = *state_ptr;
    unsigned int i;

    for (i = 0; i < len; i++) {
        s = table[(unsigned char)(s ^ *data)] ^ (s >> 8);
        data++;
    }
    *state_ptr = (unsigned short)s;
}
