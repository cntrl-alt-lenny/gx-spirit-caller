#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

extern int Runtime_GetStringLength(const char *s);
extern unsigned char gDwcHttpUrlScheme[], gDwcHttpHttpsPrefix[], gDwcHttpPortSeparator[], gDwcHttpPathSeparator[];
typedef struct {
    char pad[0x1024];
    char text[0x100];
    unsigned char *host;
    unsigned char *path;
    int mode;
    unsigned short port;
} Context;
int DwcHttp_ParseUrl(Context *self, const char *text) {
    unsigned char *port = 0;
    unsigned char *p;
    int length;
    if ((unsigned int)Runtime_GetStringLength(text) >= 0x100) return 0;
    strncpy(self->text, text, 0x100);
    length = Runtime_GetStringLength(text);
    if (length != Runtime_GetStringLength(self->text)) return 0;
    p = strstr((unsigned char *)self->text, gDwcHttpUrlScheme);
    if (p) {
        self->host = (unsigned char *)self + 0x102b;
        self->mode = 0;
        self->port = 0x50;
    } else {
        p = strstr((unsigned char *)self->text, gDwcHttpHttpsPrefix);
        if (!p) return 0;
        self->host = p + 8;
        self->mode = 1;
        self->port = 0x1bb;
    }
    p = strstr(self->host, gDwcHttpPortSeparator);
    if (p) {
        *p = 0;
        port = p + 1;
    }
    p = strstr(self->host, gDwcHttpPathSeparator);
    if (!p) {
        self->path = 0;
    } else {
        *p = 0;
        self->path = p + 1;
    }
    if (port) self->port = atol((char *)port);
    return 1;
}

