#include <runtime/stdio.h>

extern char gGsServerIntFormat[]; /* "%d" */
struct GsServer;
extern void GsServer_SetStringField(struct GsServer *server, char *name, char *value);

void GsServer_SetIntField(void *p0, void *p1, int value) {
    char rec[20];

    sprintf(rec, gGsServerIntFormat, value);
    GsServer_SetStringField(p0, p1, rec);
}
