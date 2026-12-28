#include <runtime/string.h>

#include "../game/server_browser.h"

extern char gGsServerListAssertText[];    /* "slist != NULL" */
extern char gGsServerListCallbackAssertText[];    /* "callback != NULL" */
extern void Runtime_SetRandomSeed(unsigned int seed);
extern void Gs_DoNothing();

/* Sets up a server list. Does nothing when the online services are not available, unless told to
 * ignore that. */
void GsServerList_InitList(GsServerList *list, const char *gameName, const char *fromName,
                   const char *secretKey, int version, int ignoreAvailability,
                   GsListCallback callback, void *arg) {
    if (list == 0) {
        Assert_Fail(gGsServerListAssertText, gGsServerListFileName, 0, 0x11c);
    }
    if (ignoreAvailability == 0 && gGsServiceStatus != 1) {
        return;
    }
    list->state = GS_LIST_DISCONNECTED;
    GsServerList_InitServerArray(list);
    GsServer_GetStringTable(list);
    strcpy(list->gameName, gameName);
    strcpy(list->fromName, fromName);
    strcpy(list->secretKey, secretKey);
    list->callback = callback;
    list->message5Callback = 0;
    if (callback == 0) {
        Assert_Fail(gGsServerListCallbackAssertText, gGsServerListFileName, 0, 0x132);
    }
    list->arg = arg;
    list->sortKey = gGsServerEmptyString;
    list->publicAddress = 0;
    list->socket = -1;
    list->inBuffer = 0;
    list->inBufferLength = 0;
    list->keys = 0;
    list->expectedCount = -1;
    list->numPopularValues = 0;
    list->unk4a4 = 0;
    list->version = version;
    GsServerList_SetLastError(list, gGsServerEmptyString);
    list->unk5cc = 0;
    Runtime_SetRandomSeed(Gs_GetMilliseconds());
    Gs_DoNothing();
}
