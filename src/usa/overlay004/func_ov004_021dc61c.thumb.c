#pragma thumb on
#include "ov004_aoss.h"
/* Finds the block of the given sort in a message and reads the networks in it. */
extern u8 data_ov004_0220a030[];    /* the block's type for each sort */
int func_ov004_021dc61c(int sort, u8 *data, int size, AossNetworks *networks, u8 (*names)[0x80]) {
    u32 received = 0;
    AossBlock *block;
    AossNetworks *out;
    int length;
    int result;

    if (size <= 0) return -2;
    for (;;) {
        block = (AossBlock *)data;
        if (block->type == data_ov004_0220a030[sort]) break;
        length = func_ov004_021dbb08(block->length) + 4;
        data += length;
        size -= length;
        if (size <= 0) return -4;
    }
    data += 4;
    length = func_ov004_021dbb08(block->length);
    out = &networks[sort];
    do {
        block = (AossBlock *)data;
        switch (block->type) {
        case 3:
            result = func_ov004_021dc854(block, &out->wep64);
            received |= 1;
            break;
        case 4:
            result = func_ov004_021dc854(block, &out->wep128);
            received |= 2;
            break;
        case 5:
            result = func_ov004_021dc784(block, &out->wpaTkip);
            received |= 4;
            break;
        case 6:
            result = func_ov004_021dc784(block, &out->wpaAes);
            received |= 8;
            break;
        case 10:
            result = func_ov004_021dc740(block, names[sort + 3]);
            break;
        default:
            result = -3;
            break;
        }
        if (result != 0) return result;
        size = func_ov004_021dbb08(block->length) + 4;
        data += size;
        length -= size;
    } while (length > 0);
    data_ov004_022913d0.received |= received;
    return 0;
}
