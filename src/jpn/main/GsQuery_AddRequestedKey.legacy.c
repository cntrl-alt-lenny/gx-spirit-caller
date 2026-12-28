#include "../game/server_browser.h"

void GsQuery_AddRequestedKey(GsQueryEngine *p, unsigned char value) {
    if (p->numRequestedKeys < GS_MAX_REQUESTED_KEYS) {
        int old = p->numRequestedKeys;
        p->numRequestedKeys = old + 1;
        p->requestedKeys[old] = value;
    }
}
