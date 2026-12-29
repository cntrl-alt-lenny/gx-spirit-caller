#include "../game/server_browser.h"
#include "../game/buddy_service.h"
#include "../game/gs_encoding.h"

void GsServerList_InitCipher(GsServerList *o, signed char *in, int len) {
    signed char t;
    int i;
    int n = Runtime_GetStringLength((const char *)o->secretKey);
    signed char *name = (signed char *)o->secretKey;
    int c;

    for (i = 0; i < len; i++) {
        c = name[i % n];
        t = o->challenge[i % 8] ^ in[i];
        o->challenge[(i * c) % 8] ^= t;
    }
    GsCipher_InitState(o->cipher.table, (unsigned char *)o->challenge, 8);
}
