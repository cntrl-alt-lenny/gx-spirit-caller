#include "../game/nat_data.h"
#include "../game/gs_service_data.h"
#include "../game/format_text.h"
#include "../game/datagrams.h"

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
