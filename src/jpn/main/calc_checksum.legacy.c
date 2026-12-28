/* The Internet checksum of one block, as it goes into a header; 0 is given as 0xffff. */
#include "../game/cps.h"

int calc_checksum(u8 *data, int size) {
    int sum = calc_checksum_do(data, size, 0);

    return invert_checksum((u16)sum);
}
