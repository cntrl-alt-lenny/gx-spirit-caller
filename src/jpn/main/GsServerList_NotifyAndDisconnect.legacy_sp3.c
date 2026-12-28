#include <runtime/string_compare.h>

#include "../game/server_browser.h"

extern char *gGsServerListQueryErrorPrefix;     /* "Query Error: " */

/* Gives up the connection to the list server. If the buffer holds an error text, reports it
 * first. */
void GsServerList_NotifyAndDisconnect(GsServerList *list) {
    unsigned int len;
    char *prefix;
    char *prefixAgain;
    char *text;

    len = list->inBufferLength;
    if ((int)len > 0) {
        prefix = gGsServerListQueryErrorPrefix;
        if (len > func_020aace8(prefix)) {
            text = (char *)list->inBuffer;
            prefixAgain = gGsServerListQueryErrorPrefix;
            if (strncmp((unsigned char *)text, (unsigned char *)prefixAgain,
                        func_020aace8(prefixAgain)) == 0) {
                GsServerList_SetLastError(list, text + func_020aace8(prefix));
                list->callback(list, GS_LIST_EVENT_ERROR, gGsNoServer, list->arg);
            }
        }
    }

    list->callback(list, GS_LIST_EVENT_DISCONNECTED, gGsNoServer, list->arg);
    GsServerList_Disconnect(list);
}
