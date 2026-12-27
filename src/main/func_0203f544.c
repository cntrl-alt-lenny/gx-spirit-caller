/* func_0203f544: build a small record on the stack from a0, fold it
 * into a second stack buffer, then stamp a substring of a1 into a
 * fixed byte offset of that buffer. Pure side-effecting init, no
 * return value. */

extern void DGT_Hash1Reset(void *ctx);
extern void DGT_Hash1SetSource(void *ctx, void *data, int len);
extern void DGT_Hash1GetDigest_R(void *out, void *ctx);
extern void func_02094688(void *a0, void *a1, int a2);

void func_0203f544(void *a0, void *a1) {
    unsigned char bufB[0x14];
    unsigned char bufA[0x58];

    DGT_Hash1Reset(bufA);
    DGT_Hash1SetSource(bufA, a0, 0x18);
    DGT_Hash1GetDigest_R(bufB, bufA);
    func_02094688(bufB + 3, a1, 0xd);
}
