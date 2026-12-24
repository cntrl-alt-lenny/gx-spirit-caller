#pragma thumb on
#include "ov004_warp.h"

/* The MD5 digest of a piece of data. */
void Ov004_GetMd5(u8 *digest, const void *data, u32 size) {
    WarpMd5 md5;

    Ov004_Md5Init(&md5);
    Ov004_Md5Update(&md5, data, size);
    Ov004_Md5Final(digest, &md5);
}
