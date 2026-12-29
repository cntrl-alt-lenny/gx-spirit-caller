#include "../game/gs_encoding.h"
#include "../game/digest_state.h"

/* Gs_ResetDigest: minimal pass-through thunk to DGT_Hash1Reset. */

void Gs_ResetDigest(void *p) {
    DGT_Hash1Reset(p);
}
