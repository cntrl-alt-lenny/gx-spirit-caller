#include "../game/gs_encoding.h"

void GsServerList_DecryptBuffer(void *obj, unsigned char *buf, int count) {
    int i;
    for (i = 0; i < count; i++) {
        buf[i] = GsCipher_DecryptByte(obj, buf[i]);
    }
}
