#include "../game/buddy_service.h"
#include "../game/gs_encoding.h"

typedef struct {
    char          _0[0x54];
    signed char   name[0x20];
    signed char   key[8];
    char          _7c[0x440];
    unsigned char sbox[0x100];
} obj_0206a984_t;

void GsServerList_InitCipher(obj_0206a984_t *o, signed char *in, int len) {
    signed char t;
    int i;
    int n = Runtime_GetStringLength((const char *)o->name);
    signed char *name = o->name;
    int c;

    for (i = 0; i < len; i++) {
        c = name[i % n];
        t = o->key[i % 8] ^ in[i];
        o->key[(i * c) % 8] ^= t;
    }
    GsCipher_InitState(o->sbox, (unsigned char *)o->key, 8);
}
