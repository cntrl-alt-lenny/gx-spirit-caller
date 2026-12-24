/* Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm (md5c.c in RFC 1321).
 * Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All rights reserved.
 * The full notice and licence are in THIRD-PARTY.md. */
#pragma thumb on
#include "ov004_warp.h"

/* Little-endian bytes to words, for MD5. */
void Ov004_Md5Decode(u32 *out, const u8 *in, u32 size) {
    u32 i, j;

    for (i = 0, j = 0; j < size; i++, j += 4) {
        out[i] =
            (u32)in[j] | ((u32)in[j + 1] << 8) | ((u32)in[j + 2] << 16) | ((u32)in[j + 3] << 24);
    }
}
