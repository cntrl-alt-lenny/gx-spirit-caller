#include "../game/server_browser.h"
#include "../game/network_text.h"

#include "runtime/intrinsics.h"
#include <runtime/stdio.h>

struct GsServer;

void GsServer_ParseGroupedFields(struct GsServer *rec, signed char *p, int n) {
    int len;
    signed char *key;
    signed char *names;
    int group, count, row, col;
    unsigned short rowCount;
    char buf[128];
    while (*p) {
        len = GsServerList_CStringSize(p, n);
        if (len < 0) {
            return;
        }
        key = p;
        n -= len;
        p += len;
        len = GsServerList_CStringSize(p, n);
        if (len < 0) {
            return;
        }
        {
            signed char *value = p;
            p += len;
            n -= len;
            GsServer_SetStringField(rec, (char *)key, (char *)value);
        }
    }
    p++;
    n--;
    for (group = 0; group < 2; group++) {
        if (n < 2) {
            return;
        }
        __memcpy(&rowCount, p, sizeof(rowCount));
        p += 2;
        names = p;
        rowCount = ((rowCount >> 8) & 0xff) | ((rowCount << 8) & 0xff00);
        count = 0;
        n -= 2;
        while (*p) {
            len = GsServerList_CStringSize(p, n);
            if (len < 0) {
                return;
            }
            if (len > 100) {
                return;
            }
            p += len;
            n -= len;
            count++;
        }
        p++;
        n--;
        for (row = 0; row < rowCount; row++) {
            key = names;
            for (col = 0; col < count; col++) {
                len = GsServerList_CStringSize(p, n);
                if (len < 0) {
                    return;
                }
                sprintf(buf, gGsServerRowKeyFormat, key, row);
                GsServer_SetStringField(rec, buf, (char *)p);
                p += len;
                n -= len;
                key += Runtime_GetStringLength((const char *)key) + 1;
            }
        }
    }
}
