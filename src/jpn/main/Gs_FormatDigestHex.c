#include "../game/buddy_service.h"

#include "../game/digest_state.h"

extern void Gs_ResetDigest(void *p);
extern void Gs_UpdateDigest(void *context, void *data, unsigned int size);
extern void Gs_FinishDigest(void *digest, void *context);
extern void Gs_FormatHex16(const unsigned char *src, char *dst);

/* Writes the digest of the data to `out`: 32 hex digits and a zero. */
void Gs_FormatDigestHex(char *data, int size, char *out) {
    unsigned char digest[16];
    Md5Context context;

    Gs_ResetDigest(&context);
    Gs_UpdateDigest(&context, data, size);
    Gs_FinishDigest(digest, &context);
    Gs_FormatHex16(digest, out);
}
