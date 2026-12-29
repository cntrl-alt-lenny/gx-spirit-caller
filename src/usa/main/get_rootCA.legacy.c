#include "../game/secure_session.h"
#include "../game/cps.h"

#include <runtime/string_compare.h>

CpsSslPublicKey *get_rootCA(CpsSsl *c, const char *key) {
    int i;
    CpsSslPublicKey **t;
    int n;
    n = c->rootCaCount;
    i = 0;
    if (n > 0) {
        t = c->rootCas;
        do {
            if (strcmp((const u8 *)t[i]->name, (const u8 *)key) == 0) {
                return t[i];
            }
            i++;
        } while (i < n);
    }
    return 0;
}
