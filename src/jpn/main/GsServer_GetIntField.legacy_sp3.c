#include <runtime/stdio.h>
#include <runtime/string_compare.h>

#include "../game/server_browser.h"

extern unsigned int gGsServerPingKey[2];              /* "ping" */
extern const unsigned short gCharClasses[];        /* what each ASCII character is */

/* The value of a key as a number. `fallback` if the server has no such key, or if its value does
 * not start with a digit. The name "ping" gives the server's ping. */
int GsServer_GetIntField(GsServer *server, const unsigned char *name, int fallback) {
    const char *value;
    int c;

    if (strcmp(name, (const unsigned char *)gGsServerPingKey) == 0) {
        return GsServer_GetPing(server);
    }
    value = GsServer_GetStringField(server, (const char *)name, 0);
    if (value == 0
        || (c = *(const unsigned char *)value,
            !(c < 0 || c >= 0x80 ? 0 : gCharClasses[c] & 8))) {
        return fallback;
    }
    return atol(value);
}
