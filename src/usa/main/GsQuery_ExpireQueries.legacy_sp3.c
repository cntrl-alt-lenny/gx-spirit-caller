#include "../game/datagrams.h"

void GsQuery_ExpireQueries(GsQuery *o) {
    unsigned int now = Gs_GetMilliseconds();
    GsServer *n;

    while ((n = o->active.head) != 0) {
        if (now <= n->ping + 2500) {
            return;
        }
        n->listFlags |= 0x10;
        o->active.head->ping = 2500;
        o->active.head->listFlags &= 0xd3;
        o->callback(o, 1, o->active.head, o->user);
        GsQuery_PopServer(&o->active);
    }
}
