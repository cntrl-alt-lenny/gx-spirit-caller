#include "../game/gs_key_names.h"
#include "../game/datagrams.h"

extern int GsServerList_CStringSize(signed char *s, int n);
struct GsServer;
extern void GsServer_SetStringField(struct GsServer *server, char *name, char *value);
extern void GsServer_ParseGroupedFields(GsServer *rec, signed char *p, int len);

void GsQuery_HandleBinaryReply(GsQuery *o, GsServer *rec, signed char *p, int len) {
    int i;
    int n;

    if (*p != 0) {
        return;
    }
    p += 5;
    len -= 5;
    if (rec->state & 4) {
        for (i = 0; i < o->numRequestedKeys; i++) {
            n = GsServerList_CStringSize(p, len);
            if (n < 0) {
                break;
            }
            GsServer_SetStringField(rec, gGsKeyNames[o->requestedKeys[i]],
                                    (char *)p);
            p += n;
            len -= n;
        }
        rec->state |= 0x41;
    } else {
        GsServer_ParseGroupedFields(rec, p, len);
        rec->state |= 0x43;
    }
    rec->state &= 0xf3;
    rec->ping = Gs_GetMilliseconds() - rec->ping;
    GsQuery_RemoveServer(&o->active, rec);
    o->callback(o, 0, rec, o->arg);
}
