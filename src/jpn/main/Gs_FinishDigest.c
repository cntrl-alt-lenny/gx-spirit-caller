#include "../game/digest_state.h"

extern void DGT_Hash1GetDigest_R(unsigned char *out, Md5Context *ctx);

void Gs_FinishDigest(void *digest, void *context) {
    DGT_Hash1GetDigest_R(digest, context);
}
