/* Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm (md5c.c in RFC 1321).
 * Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All rights reserved.
 * The full notice and licence are in THIRD-PARTY.md. */
#pragma thumb on
#include "ov004_warp.h"

/* Ends an MD5 digest. */
void Ov004_Md5Final(u8 *digest, WarpMd5 *md5) {
    u8 bits[8];
    u32 index, padding;

    Ov004_Md5Encode(bits, md5->count, 8);
    index = (md5->count[0] >> 3) & 0x3f;
    padding = (index < 56) ? (56 - index) : (120 - index);
    Ov004_Md5Update(md5, gOv004_Md5Padding, padding);
    Ov004_Md5Update(md5, bits, 8);
    Ov004_Md5Encode(digest, md5->state, 16);
    Ov004_Md5Memset((u8 *)md5, 0, sizeof(*md5));
}
