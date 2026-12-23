#pragma thumb on
#include "ov004_warp.h"
/* The MD5 digest of a piece of data. */
void func_ov004_021df450(u8 *digest, const void *data, u32 size) {
    WarpMd5 md5;
    func_ov004_021dfe48(&md5);
    func_ov004_021dfdc8(&md5, data, size);
    func_ov004_021dfd6c(digest, &md5);
}
