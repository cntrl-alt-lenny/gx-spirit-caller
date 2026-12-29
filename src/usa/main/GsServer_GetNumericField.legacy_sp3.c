#include "../game/runtime_math.h"
#include "../game/server_browser.h"

/* The value of a key as a number, or `fallback` if the server has no such key. */
double GsServer_GetNumericField(GsServer *server, const char *name, double fallback) {
    const char *value = GsServer_GetStringField(server, name, 0);

    if (value != 0) {
        fallback = Runtime_ParseDoubleValue(value);
    }
    return fallback;
}
