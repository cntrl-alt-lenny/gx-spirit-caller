#include "../game/digest_state.h"

extern void DGT_Hash1SetSource(Md5Context *ctx, const unsigned char *data, unsigned int len);

void Gs_UpdateDigest(void *context, void *data, unsigned int size) {
    DGT_Hash1SetSource(context, data, size);
}
