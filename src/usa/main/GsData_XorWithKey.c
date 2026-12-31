#include "../game/gs_data.h"
#include "../game/data_strings.h"

/* GsData_XorWithKey: in-place XOR-decrypt of buf[0..len) against a NUL-
 * terminated key string held at the global pointer gGsDataXorKey.
 * The key pointer wraps back to the start whenever the next key byte
 * is NUL (asm reloads [&gGsDataXorKey] on the zero test).
 */

void GsData_XorWithKey(signed char *buf, int len) {
    signed char *key = gGsDataXorKey;
    int i;
    for (i = 0; i < len; i++) {
        buf[i] ^= *key;
        key++;
        if (*key == 0) {
            key = gGsDataXorKey;
        }
    }
}
