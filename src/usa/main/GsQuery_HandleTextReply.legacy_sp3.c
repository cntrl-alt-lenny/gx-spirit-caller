#include "../game/network_text.h"

#include <runtime/string_compare.h>

#include "../game/datagrams.h"

extern void GsServer_ParseTextFields(GsServer *rec, signed char *);
void GsQuery_HandleTextReply(GsQuery *o, GsServer *n, unsigned char *p, int unused3) {
    int found = strstr(p, (unsigned char *)gGsQueryFinalTag) != 0;
    GsServer_ParseTextFields(n, (signed char *)p);
    if (!found) {
        return;
    }
    if (n->state & 4) {
        n->state |= 0x41;
    } else {
        n->state |= 0x42;
    }
    n->state &= 0xf3;
    n->ping = Gs_GetMilliseconds() - n->ping;
    GsQuery_RemoveServer(&o->active, n);
    o->callback(o, 0, n, o->arg);
}
