/* MATHi_CRC8Update: byte-at-a-time table-driven checksum/hash update --
 * state = table[state ^ *data++] for each of `len` bytes, then stores
 * the final state back through *state_ptr.
 */
#include "../game/digest_tables.h"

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
