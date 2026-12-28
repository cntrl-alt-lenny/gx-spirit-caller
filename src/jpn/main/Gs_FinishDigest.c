#include "game/digest_state.h"

/* Gs_FinishDigest: minimal pass-through thunk to DGT_Hash1GetDigest_R. */

extern void DGT_Hash1GetDigest_R(unsigned char *out, Md5Context *ctx);

void Gs_FinishDigest(void *p, void *arg1) {
    DGT_Hash1GetDigest_R(p, arg1);
}
