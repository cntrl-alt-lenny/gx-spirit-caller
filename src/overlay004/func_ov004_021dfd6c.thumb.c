#pragma thumb on
#include "ov004_warp.h"
/* Ends an MD5 digest. */
void func_ov004_021dfd6c(u8 *digest, WarpMd5 *md5) {
    u8 bits[8];
    u32 index, padding;
    func_ov004_021df4e0(bits, md5->count, 8);
    index = (md5->count[0] >> 3) & 0x3f;
    padding = (index < 56) ? (56 - index) : (120 - index);
    func_ov004_021dfdc8(md5, data_ov004_0220a36c, padding);
    func_ov004_021dfdc8(md5, bits, 8);
    func_ov004_021df4e0(digest, md5->state, 16);
    func_ov004_021df47c((u8 *)md5, 0, sizeof(*md5));
}
