#include "../game/datagrams.h"

extern char gGsNatHostNameFormat[];        /* "%s.%s" */
extern char gGsGameName[];        /* the name of the game for the service */

extern int snprintf(unsigned char *dst, unsigned int limit, const char *fmt, ...);

unsigned int GsNat_ResolvePrefixedHost(char *host, char *domain) {
    char text[0x80];
    char *name;

    if (host == 0) {
        snprintf((unsigned char *)text, sizeof(text), gGsNatHostNameFormat, gGsGameName, domain);
        name = text;
    } else {
        name = host;
    }
    return GsNat_ResolveHost(name);
}
