/* Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm (md5c.c in RFC 1321).
 * Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All rights reserved.
 * The full notice and licence are in THIRD-PARTY.md. */
#pragma thumb on
#include "ov004_warp.h"
/* Words to little-endian bytes, for MD5. */
void func_ov004_021df2cc(u8 *out, const u32 *in, u32 size) {
    u32 i, j;
    for (i = 0, j = 0; j < size; i++, j += 4) {
        out[j] = (u8)(in[i] & 0xff);
        out[j + 1] = (u8)((in[i] >> 8) & 0xff);
        out[j + 2] = (u8)((in[i] >> 16) & 0xff);
        out[j + 3] = (u8)((in[i] >> 24) & 0xff);
    }
}
