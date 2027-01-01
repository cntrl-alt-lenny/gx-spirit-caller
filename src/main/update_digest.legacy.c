#include "game/cps.h"
#include <nitro/cps_hash.h>

/* Adds data to both sums over the handshake. `context` is a CpsSsl. */
void update_digest(char *context, const void *data, int size) {
    CPSi_sha1_calc(&((CpsSsl *)context)->handshakeSha1, data, size);
    CPSi_md5_calc(&((CpsSsl *)context)->handshakeMd5, data, size);
}
