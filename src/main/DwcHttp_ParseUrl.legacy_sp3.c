#include "game/buddy_service.h"
#include "game/dwc_http.h"
#include "game/network_text.h"

#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

/* Splits a URL into server, port and path. The port is 80, or 443 for https, unless the URL names
 * one. Returns 0 if the URL is too long or begins with something else, else 1. */
int DwcHttp_ParseUrl(DwcHttp *self, const char *text) {
    unsigned char *port = 0;
    unsigned char *p;
    int length;
    if ((unsigned int)Runtime_GetStringLength(text) >= 0x100) {
        return 0;
    }
    strncpy(self->url, text, 0x100);
    length = Runtime_GetStringLength(text);
    if (length != Runtime_GetStringLength(self->url)) {
        return 0;
    }
    p = strstr((unsigned char *)self->url, (unsigned char *)gDwcHttpUrlScheme);
    if (p) {
        self->host = self->url + 7;
        self->secure = 0;
        self->port = 80;
    } else {
        p = strstr((unsigned char *)self->url, (unsigned char *)gDwcHttpHttpsPrefix);
        if (!p) {
            return 0;
        }
        self->host = (char *)p + 8;
        self->secure = 1;
        self->port = 443;
    }
    p = strstr((unsigned char *)self->host, (unsigned char *)gDwcHttpPortSeparator);
    if (p) {
        *p = 0;
        port = p + 1;
    }
    p = strstr((unsigned char *)self->host, (unsigned char *)gDwcHttpPathSeparator);
    if (!p) {
        self->path = 0;
    } else {
        *p = 0;
        self->path = (char *)p + 1;
    }
    if (port) {
        self->port = atol((char *)port);
    }
    return 1;
}

