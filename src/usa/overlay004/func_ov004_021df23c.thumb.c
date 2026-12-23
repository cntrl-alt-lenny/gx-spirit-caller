#pragma thumb on
#include "ov004_warp.h"
/* The MD5 digest of a piece of data. */
void func_ov004_021df23c(u8 *digest, const void *data, u32 size) {
    WarpMd5 md5;
    func_ov004_021dfc34(&md5);
    func_ov004_021dfbb4(&md5, data, size);
    func_ov004_021dfb58(digest, &md5);
}
