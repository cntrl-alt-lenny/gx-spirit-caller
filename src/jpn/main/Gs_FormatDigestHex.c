#include "../game/buddy_service.h"

/* The size is the room the original keeps for it on the stack. */
typedef struct {
    char unk00[0x58];
} DigestContext;

extern void Gs_ResetDigest(void *context);
extern void Gs_UpdateDigest(void *context, void *data, unsigned int size);
extern void Gs_FinishDigest(void *digest, void *context);
extern void Gs_FormatHex16(const unsigned char *digest, char *out);

/* Writes the digest of the data to `out`: 32 hex digits and a zero. */
void Gs_FormatDigestHex(char *data, int size, char *out) {
    unsigned char digest[16];
    DigestContext context;

    Gs_ResetDigest(&context);
    Gs_UpdateDigest(&context, data, size);
    Gs_FinishDigest(digest, &context);
    Gs_FormatHex16(digest, out);
}
