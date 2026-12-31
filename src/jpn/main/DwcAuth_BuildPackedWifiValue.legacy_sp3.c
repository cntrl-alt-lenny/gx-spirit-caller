#include "../game/network_tables.h"
typedef unsigned long long u64;
typedef unsigned char u8;

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

u64 DwcAuth_BuildPackedWifiValue(unsigned int a, unsigned int b, unsigned int c, unsigned int d) {
    union { u64 packed; u8 bytes[8]; } value, copy;
    int i;

    value.packed = ((u64)d & 3) | (((u64)c & 1) << 2)
                 | (((u64)b & 0xffffff) << 3) | (((u64)a & 0xffff) << 27);
    for (i = 0; i < 6; i++) {
        value.bytes[i] ^= 0xd6;
    }
    for (i = 0; i < 5; i++) {
        int x = value.bytes[i];
        value.bytes[i] = gDwcAuthNibbleSubstitution[(x >> 4) & 15] << 4 | gDwcAuthNibbleSubstitution[x & 15];
    }

    MI_CpuCopyBytes(&value, &copy, 8);
    for (i = 0; i < 5; i++) {
        value.bytes[gDwcAuthWifiByteOrder[i]] = copy.bytes[i];
    }

    value.bytes[7] = 0;
    value.bytes[6] = 0;
    value.bytes[5] &= 7;
    value.packed <<= 1;
    value.bytes[0] |= (value.bytes[5] >> 3) & 1;
    for (i = 0; i < 6; i++) {
        value.bytes[i] ^= 0x67;
    }
    value.bytes[7] = 0;
    value.bytes[6] = 0;
    value.bytes[5] &= 7;
    return value.packed;
}
