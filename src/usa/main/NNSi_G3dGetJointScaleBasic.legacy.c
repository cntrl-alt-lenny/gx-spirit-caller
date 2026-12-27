typedef unsigned char u8;
typedef unsigned int u32;

void NNSi_G3dGetJointScaleBasic(u32 *obj, u32 *src, u8 *arg, int mask) {
    if (mask & 4) {
        obj[0] |= 1;
    } else {
        obj[1] = src[0];
        obj[2] = src[1];
        obj[3] = src[2];
    }
    obj[0] |= 0x18;
}
