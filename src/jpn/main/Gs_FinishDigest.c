#include "../game/gs_encoding.h"
#include "../game/digest_state.h"

void Gs_FinishDigest(void *digest, void *context) {
    DGT_Hash1GetDigest_R(digest, context);
}
