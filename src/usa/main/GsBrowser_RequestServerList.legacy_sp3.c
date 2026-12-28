#include <runtime/stdio.h>

#include "../game/server_browser.h"

#define KEY_LIST_SIZE 0x100

extern char gGsBrowserKeyFormat[];    /* "\%s" */

/* Asks the list server for the servers. `keys` are numbers of key names. Unless `async`, returns
 * only when the list is in and no query is left active, or after an error. */
int GsBrowser_RequestServerList(GsBrowser *browser, int async, int disconnectOnComplete,
                                unsigned char *keys, int numKeys, const char *filter,
                                int options, int maxServers) {
    char keyList[KEY_LIST_SIZE] = {0};
    int length = 0;
    int i = 0;
    int result;

    browser->disconnectOnComplete = disconnectOnComplete;
    browser->engine.numRequestedKeys = 0;
    for (; i < numKeys; i++) {
        const char *name = gGsKeyNames[keys[i]];

        if (length + Runtime_GetStringLength(name) + 1 >= KEY_LIST_SIZE) {
            break;
        }
        length += sprintf(keyList + length, gGsBrowserKeyFormat, name);
        GsQuery_AddRequestedKey(&browser->engine, keys[i]);
    }
    result = GsServerList_SendListRequest(&browser->list, keyList, (char *)filter, options,
                                          maxServers);
    if (result != 0) {
        return result;
    }
    if (async != 0) {
        return result;
    }
    {
        int status = result;

        while (browser->list.state == GS_LIST_RECEIVING
               || (browser->engine.active.count > 0 && status == 0)) {
            Gs_Sleep(10);
            status = GsBrowser_UpdateBrowser(browser);
        }
        return status;
    }
}
