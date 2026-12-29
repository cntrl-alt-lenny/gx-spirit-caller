#include "../game/digest_state.h"

/* Gs_ResetDigest: minimal pass-through thunk to DGT_Hash1Reset. */

extern void DGT_Hash1Reset(Md5Context *ctx);

void Gs_ResetDigest(void *p) {
    DGT_Hash1Reset(p);
}
