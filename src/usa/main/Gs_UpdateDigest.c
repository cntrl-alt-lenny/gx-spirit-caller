#include "game/digest_state.h"

/* Gs_UpdateDigest: minimal pass-through thunk to DGT_Hash1SetSource. */

extern void DGT_Hash1SetSource(Md5Context *ctx, const unsigned char *data, unsigned int len);

void Gs_UpdateDigest(void *p, void *arg1, unsigned int arg2) {
    DGT_Hash1SetSource(p, arg1, arg2);
}
