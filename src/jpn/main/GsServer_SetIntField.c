#include <runtime/stdio.h>

extern char gGsServerIntFormat[]; /* "%d" */
struct GsServer;
extern void GsServer_SetStringField(struct GsServer *server, char *name, char *value);

void GsServer_SetIntField(void *server, void *name, int value) {
    char text[20];

    sprintf(text, gGsServerIntFormat, value);
    GsServer_SetStringField(server, name, text);
}
