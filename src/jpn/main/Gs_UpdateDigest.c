#include "../game/gs_encoding.h"
#include "../game/digest_state.h"

void Gs_UpdateDigest(void *context, void *data, unsigned int size) {
    DGT_Hash1SetSource(context, data, size);
}
