#include "../game/secure_session.h"
#include "../game/cps.h"

/* Returns the first of our cipher suites that is in the list, or 0. */
unsigned short select_method(void *list, int count, int stride) {
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (has_method(list, count, stride, gSslCipherSuites[i])) {
            return gSslCipherSuites[i];
        }
    }
    return 0;
}
