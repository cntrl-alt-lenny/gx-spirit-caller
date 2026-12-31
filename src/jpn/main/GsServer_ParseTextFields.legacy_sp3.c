#include "../game/server_list.h"
#include "../game/network_text.h"

struct GsServer;

void GsServer_ParseTextFields(struct GsServer *rec, signed char *s) {
    signed char *name;
    signed char *value;
    name = GsServer_NextToken(s + 1, 0x5c);
    if (name == 0) {
        return;
    }
    do {
        value = GsServer_NextToken(0, 0x5c);
        if (value == 0) {
            value = gGsServerEmptyValueText;
        }
        if (GsServer_ShouldStoreKey((char *)name) != 0) {
            GsServer_SetStringField(rec, (char *)name, (char *)value);
        }
        name = GsServer_NextToken(0, 0x5c);
    } while (name != 0);
}
