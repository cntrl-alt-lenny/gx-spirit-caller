#include "../game/dwc_ap.h"
#include "../game/digest_state.h"

/* MI_CpuCopyBytes  copies memory */

/* Hashes 24 bytes and writes 13 bytes of the digest, from the fourth on, to out. */
void DwcAp_CopyDigestSlice(const void *data, void *out) {
    unsigned char digest[0x14];
    Md5Context context;

    DGT_Hash1Reset(&context);
    DGT_Hash1SetSource(&context, data, 24);
    DGT_Hash1GetDigest_R(digest, &context);
    MI_CpuCopyBytes(digest + 3, out, 13);
}
