#include "../game/network_tables.h"
#include "../game/data_strings.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

void DwcAp_DecodeKeyBytes(unsigned char *in, unsigned char *out) {
    unsigned char tmp[13];
    int i;

    for (i = 0; i < 13; i++) {
        out[i] = in[i] ^ in[i % 7 + 13];
    }
    for (i = 0; i < 7; i++) {
        out[i + 3] ^= in[i + 13];
    }
    for (i = 0; i < 13; i++) {
        out[i] ^= gDwcApKeyFirstTableXorPointer[i];
    }
    MI_CpuCopyBytes(out, tmp, 13);
    for (i = 0; i < 13; i++) {
        out[gDwcApKeyByteOrder[i]] = tmp[i];
    }
    for (i = 0; i < 13; i++) {
        out[i] ^= gDwcApKeyPostShuffleXorKey[i];
    }
    for (i = 0; i < 13; i++) {
        int b = out[i];
        out[i] = (gDwcApKeyNibbleTable[(b >> 4) & 0xf] << 4) | gDwcApKeyNibbleTable[b & 0xf];
    }
    for (i = 0; i < 3; i++) {
        out[i] = out[i] ^ out[i + 6];
        out[i + 3] = out[i + 3] ^ out[i + 9];
        out[i + 6] = out[i + 6] ^ out[i + 3];
        out[i + 9] = out[i + 9] ^ out[i];
        out[12] = out[12] ^ out[i];
    }
}
