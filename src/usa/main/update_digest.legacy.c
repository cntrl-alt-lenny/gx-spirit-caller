/* update_digest: adds the same data to the SHA-1 sum at 0x2ec and to the MD5 sum at 0x3a4. */
#include <nitro/cps_hash.h>

void update_digest(char *context, const void *data, int size) {
    CPSi_sha1_calc(context + 0x2ec, data, size);
    CPSi_md5_calc(context + 0x3a4, data, size);
}
