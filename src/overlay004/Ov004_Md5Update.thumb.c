/* Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm (md5c.c in RFC 1321).
 * Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All rights reserved.
 * The full notice and licence are in THIRD-PARTY.md. */
#pragma thumb on
#include "ov004_warp.h"

/* Adds data to an MD5 digest. */
void Ov004_Md5Update(WarpMd5 *md5, const u8 *data, u32 size) {
    u32 i, index, part;

    index = (md5->count[0] >> 3) & 0x3f;
    if ((md5->count[0] += size << 3) < (size << 3)) {
        md5->count[1]++;
    }
    md5->count[1] += size >> 29;
    part = 64 - index;
    if (size >= part) {
        Ov004_Md5Memcpy(&md5->buffer[index], data, part);
        Ov004_Md5Transform(md5->state, md5->buffer);
        for (i = part; i + 63 < size; i += 64) {
            Ov004_Md5Transform(md5->state, &data[i]);
        }
        index = 0;
    } else {
        i = 0;
    }
    Ov004_Md5Memcpy(&md5->buffer[index], &data[i], size - i);
}
