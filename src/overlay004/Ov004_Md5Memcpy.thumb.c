/* Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm (md5c.c in RFC 1321).
 * Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All rights reserved.
 * The full notice and licence are in THIRD-PARTY.md. */
#pragma thumb on
#include "ov004_warp.h"

/* memcpy, for MD5. */
void Ov004_Md5Memcpy(u8 *dst, const u8 *src, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}
