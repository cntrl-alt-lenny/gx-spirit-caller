#include "../game/digest_state.h"

extern void DGT_Hash1Reset(Md5Context *ctx);
extern void DGT_Hash1SetSource(Md5Context *ctx, const unsigned char *data, unsigned int len);
extern void DGT_Hash1GetDigest_R(unsigned char *out, Md5Context *ctx);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);   /* copies memory */

/* Hashes 24 bytes and writes 13 bytes of the digest, from the fourth on, to out. */
void DwcAp_CopyDigestSlice(const void *data, void *out) {
    unsigned char digest[0x14];
    Md5Context context;

    DGT_Hash1Reset(&context);
    DGT_Hash1SetSource(&context, data, 24);
    DGT_Hash1GetDigest_R(digest, &context);
    MI_CpuCopyBytes(digest + 3, out, 13);
}
