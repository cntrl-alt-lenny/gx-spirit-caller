/* Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm (md5c.c in RFC 1321).
 * Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All rights reserved.
 * The full notice and licence are in THIRD-PARTY.md. */
#pragma thumb on
#include "ov004_warp.h"
/* Ends an MD5 digest. */
void func_ov004_021dfb58(u8 *digest, WarpMd5 *md5) {
    u8 bits[8];
    u32 index, padding;
    func_ov004_021df2cc(bits, md5->count, 8);
    index = (md5->count[0] >> 3) & 0x3f;
    padding = (index < 56) ? (56 - index) : (120 - index);
    func_ov004_021dfbb4(md5, data_ov004_0220a10c, padding);
    func_ov004_021dfbb4(md5, bits, 8);
    func_ov004_021df2cc(digest, md5->state, 16);
    func_ov004_021df268((u8 *)md5, 0, sizeof(*md5));
}
