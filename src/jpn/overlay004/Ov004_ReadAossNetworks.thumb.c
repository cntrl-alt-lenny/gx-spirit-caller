#pragma thumb on
#include "ov004_aoss.h"

extern u8 gOv004_AossBlockTypes[];    /* the block's type for each sort */

/* Finds the block of the given sort in a message and reads the networks in it. */
int Ov004_ReadAossNetworks(int sort, u8 *data, int size, AossNetworks *networks,
                           u8 (*names)[0x80]) {
    u32 received = 0;
    AossBlock *block;
    AossNetworks *out;
    int length;
    int result;

    if (size <= 0) {
        return -2;
    }
    for (;;) {
        block = (AossBlock *)data;
        if (block->type == gOv004_AossBlockTypes[sort]) {
            break;
        }
        length = Ov004_AossNtohs(block->length) + 4;
        data += length;
        size -= length;
        if (size <= 0) {
            return -4;
        }
    }
    data += 4;
    length = Ov004_AossNtohs(block->length);
    out = &networks[sort];
    do {
        block = (AossBlock *)data;
        switch (block->type) {
        case 3:
            result = Ov004_ReadAossWepNetwork(block, &out->wep64);
            received |= 1;
            break;
        case 4:
            result = Ov004_ReadAossWepNetwork(block, &out->wep128);
            received |= 2;
            break;
        case 5:
            result = Ov004_ReadAossWpaNetwork(block, &out->wpaTkip);
            received |= 4;
            break;
        case 6:
            result = Ov004_ReadAossWpaNetwork(block, &out->wpaAes);
            received |= 8;
            break;
        case 10:
            result = Ov004_ReadAossText(block, names[sort + 3]);
            break;
        default:
            result = -3;
            break;
        }
        if (result != 0) {
            return result;
        }
        size = Ov004_AossNtohs(block->length) + 4;
        data += size;
        length -= size;
    } while (length > 0);
    gOv004_AossSession.received |= received;
    return 0;
}
